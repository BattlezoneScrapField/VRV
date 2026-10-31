<# Wave C (T-538): Pilot Falling Physics - Directional WASD Descent Slowdown Decoupling.
   Verifies pure numerical freefall model, terminal velocity invariance, 20/60/144 Hz pacing,
   jump/jet upward thrust protection, x86 patch byte patterns, DllBase wiring, and
   Public 2.0.185 binary RVA signatures. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
function Assert([bool]$Ok, [string]$Text) { if (-not $Ok) { throw "FAIL: $Text" }; $script:checks++ }
$checks = 0

$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-pilotfall-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared = Join-Path $repo 'src/shared'
    $fixture = Join-Path $PSScriptRoot 'tests/PilotFallingTests.cpp'
    foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
        $exe = Join-Path $work 'pilotfall.exe'
        $runner = Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/pilotfall.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner | Out-Host
        if ($LASTEXITCODE) { throw "PilotFallingTests did not compile ($flags)." }
        & $exe 2>&1 | Out-Host
        if ($LASTEXITCODE) { throw "PilotFallingTests failed ($flags)." }
        $checks++
    }
} finally {
    if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-pilotfall-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}

# Header hygiene: PilotFallingPhysics.h delegates OS API wrapping to EngineMessages.h.
$hdrText = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/PilotFallingPhysics.h'))
Assert ($hdrText -notmatch '(?i)#\s*include\s*[<"]windows\.h[>"]') 'PilotFallingPhysics.h stays free of direct <windows.h>.'

# Verify wiring in DllBase.cpp.
$dll = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/DllBase.cpp'))
Assert ($dll -match [regex]::Escape('#include "PilotFallingPhysics.h"')) 'DllBase includes PilotFallingPhysics.h.'
Assert ($dll -match [regex]::Escape('void PreparePilotFallingPhysics()')) 'DllBase defines PreparePilotFallingPhysics().'
Assert (([regex]::Matches($dll, [regex]::Escape('PreparePilotFallingPhysics()'))).Count -eq 3) 'DllBase installs pilot falling hook in InitialSetup and Load.'
Assert ($dll -match [regex]::Escape('vrv::physics::pilotFalling.Remove()')) 'DllBase removes pilot falling hook in PostRun.'

# Verify exact Public 2.0.185 PE RVA signature if reference binary is present on disk.
$exeCandidates = @(
    (Join-Path (Split-Path $repo -Parent) '.freebuff/public-port-185/public-2.0.185-live.exe'),
    'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R\battlezone2.exe'
)
$liveExe = $exeCandidates | Where-Object { Test-Path -LiteralPath $_ } | Select-Object -First 1
if ($liveExe) {
    $bytes = [IO.File]::ReadAllBytes($liveExe)
    $peOff = [BitConverter]::ToInt32($bytes, 0x3C)
    $numSec = [BitConverter]::ToUInt16($bytes, $peOff + 6)
    $optSize = [BitConverter]::ToUInt16($bytes, $peOff + 20)
    $imageBase = [BitConverter]::ToUInt32($bytes, $peOff + 24 + 28)
    $secTable = $peOff + 24 + $optSize

    function RvaToOffset([uint32]$rva) {
        for ($i = 0; $i -lt $numSec; ++$i) {
            $base = $secTable + $i * 40
            $vsize = [BitConverter]::ToUInt32($bytes, $base + 8)
            $vaddr = [BitConverter]::ToUInt32($bytes, $base + 12)
            $rawOffset = [BitConverter]::ToUInt32($bytes, $base + 20)
            if ($rva -ge $vaddr -and $rva -lt ($vaddr + $vsize)) {
                return $rawOffset + ($rva - $vaddr)
            }
        }
        return $null
    }

    # Public 2.0.185: Person::Sim drag site at RVA 0x16b910.
    $siteOff = RvaToOffset 0x16b910
    Assert ($siteOff -ne $null) 'Resolved RVA 0x16b910 in reference binary.'

    # Expected stock opcode sequence:
    # 0f 28 cf: movaps xmm1, xmm7
    # f3 0f 59 0d: mulss xmm1, dword ptr ds:[imageBase + 0x41d448]
    $sig = @(0x0f, 0x28, 0xcf, 0xf3, 0x0f, 0x59, 0x0d)
    for ($i = 0; $i -lt $sig.Length; ++$i) {
        Assert ($bytes[$siteOff + $i] -eq $sig[$i]) "Reference binary matches drag opcode byte $i at RVA 0x16b910."
    }

    # Address operand at +7 must point to imageBase + 0x41d448 (constant 2.5f)
    $targetAddr = [BitConverter]::ToUInt32($bytes, $siteOff + 7)
    $expectedAddr = $imageBase + 0x41d448
    Assert ($targetAddr -eq $expectedAddr) "Reference binary drag coefficient pointer resolves to imageBase + 0x41d448."

    # Verify constant float value at imageBase + 0x41d448 is 2.5f
    $c25Off = RvaToOffset 0x41d448
    $val25 = [BitConverter]::ToSingle($bytes, $c25Off)
    Assert ([Math]::Abs($val25 - [float]2.5) -lt 1e-5) "Reference constant at 0x41d448 is 2.5f."

    # Subsequent instruction at +11: f3 0f 58 0d (addss xmm1, dword ptr ds:[imageBase + 0x41d1d4])
    $sigAdd = @(0xf3, 0x0f, 0x58, 0x0d)
    for ($i = 0; $i -lt $sigAdd.Length; ++$i) {
        Assert ($bytes[$siteOff + 11 + $i] -eq $sigAdd[$i]) "Reference binary matches subsequent addss opcode byte $i."
    }

    # Verify constant float value at imageBase + 0x41d1d4 is 0.5f
    $c05Off = RvaToOffset 0x41d1d4
    $val05 = [BitConverter]::ToSingle($bytes, $c05Off)
    Assert ([Math]::Abs($val05 - [float]0.5) -lt 1e-5) "Reference constant at 0x41d1d4 is 0.5f."

    Write-Host "PASS: verified public 2.0.185 binary signature and RVA 0x16b910 ($liveExe)."
}

Write-Host 'PASS: Pilot falling physics verification suite.'
