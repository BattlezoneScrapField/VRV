<# T-968: held-WASD pilot landing input repair. Fixture + wiring + engine signature. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
function Assert([bool]$Ok, [string]$Text) { if (-not $Ok) { throw "FAIL: $Text" }; $script:checks++ }
$checks = 0

$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-pilotland-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared = Join-Path $repo 'src/shared'
    $fixture = Join-Path $PSScriptRoot 'tests/PilotLandingTests.cpp'
    foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
        $exe = Join-Path $work 'pilotland.exe'
        $runner = Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/pilotland.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner | Out-Host
        if ($LASTEXITCODE) { throw "PilotLandingTests did not compile ($flags)." }
        & $exe 2>&1 | Out-Host
        if ($LASTEXITCODE) { throw "PilotLandingTests failed ($flags)." }
    }
} finally {
    if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-pilotland-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}

# Wiring: the human branch of the existing Person::Sim observer repairs held WASD.
$pilotHost = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/EnginePilotRetreat.h'))
Assert ($pilotHost -match [regex]::Escape('#include "PilotLandingInput.h"')) 'pilot Sim hook includes PilotLandingInput.h.'
Assert ($pilotHost -match [regex]::Escape('pilotlanding::RepairHeldMovement')) 'pilot Sim hook calls RepairHeldMovement for the human branch.'
Assert ($pilotHost -match 'object\[0x2e8\]\s*&\s*0xc0') 'the repair is gated to the local human pilot.'
Assert ($pilotHost -match 'if\(!after\)') 'the repair runs before native input is consumed, not after.'

$header = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/PilotLandingInput.h'))
Assert ($header -match [regex]::Escape('kRvaThrottleUp')) 'native WASD bytes are named.'
Assert ($header -match [regex]::Escape('kIdleEpsilon')) 'idle control guard is present.'

# Exact Public 2.0.185 signature: the observer writes control floats before Sim reads them.
$capture = Join-Path (Split-Path $repo -Parent) '.freebuff/public-port-185/public-2.0.185-live.exe'
if (Test-Path -LiteralPath $capture) {
    $bytes = [IO.File]::ReadAllBytes($capture)
    $peOff = [BitConverter]::ToInt32($bytes, 0x3C)
    $numSec = [BitConverter]::ToUInt16($bytes, $peOff + 6)
    $optSize = [BitConverter]::ToUInt16($bytes, $peOff + 20)
    $secTable = $peOff + 24 + $optSize
    function RvaToOffset([uint32]$rva) {
        for ($i = 0; $i -lt $numSec; ++$i) {
            $base = $secTable + $i * 40
            $vsize = [BitConverter]::ToUInt32($bytes, $base + 8)
            $vaddr = [BitConverter]::ToUInt32($bytes, $base + 12)
            $rawSize = [BitConverter]::ToUInt32($bytes, $base + 16)
            $rawOffset = [BitConverter]::ToUInt32($bytes, $base + 20)
            if ($rva -ge $vaddr -and $rva -lt ($vaddr + [Math]::Max($vsize, $rawSize))) {
                return [int]($rawOffset + $rva - $vaddr)
            }
        }
        throw "RVA $rva is outside the capture sections."
    }
    foreach ($entry in @(
        @{ Rva = 0x16b338; Bytes = 'f30f108710070000' },  # movss xmm0,[edi+710h]
        @{ Rva = 0x16b340; Bytes = 'f30f109f1c070000' },  # movss xmm3,[edi+71ch]
        @{ Rva = 0x16b35b; Bytes = 'f30f108718070000' }   # movss xmm0,[edi+718h]
    )) {
        $fo = RvaToOffset $entry.Rva
        $actual = -join ($bytes[$fo..($fo + 7)] | ForEach-Object { $_.ToString('x2') })
        Assert ($actual -eq $entry.Bytes) "Person::Sim control-load signature at $($entry.Rva)."
    }
}
Write-Host "PASS: $checks pilot landing wiring and signature checks."
