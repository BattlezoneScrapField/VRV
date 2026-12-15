<# Wave A (T-536): Satellite View Modern RTS pure state machines, x86 bool ABI,
   Debug + Release compilation, Public 2.0.185 hook RVA signature verification,
   and mission DLL / SaveTail HNTQ wiring checks. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
function Assert([bool]$Ok, [string]$Text) { if (-not $Ok) { throw "FAIL: $Text" }; $script:checks++ }
$checks = 0

$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-satrts-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared = Join-Path $repo 'src/shared'
    foreach ($fixtureName in @('SatelliteRtsTests.cpp','SatelliteFogTests.cpp','SatelliteMinimapTests.cpp')) {
    $fixture = Join-Path $PSScriptRoot "tests/$fixtureName"
    foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
        $exe = Join-Path $work 'satrts.exe'
        $runner = Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/satrts.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner | Out-Host
        if ($LASTEXITCODE) { throw "$fixtureName did not compile ($flags)." }
        & $exe 2>&1 | Out-Host
        if ($LASTEXITCODE) { throw "$fixtureName failed ($flags)." }
        $checks++
    }
    }
} finally {
    if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-satrts-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}

# Header hygiene: neither SatelliteRts.h nor SatelliteRtsHost.h may include windows.h.
foreach ($hdr in 'SatelliteRts.h', 'SatelliteRtsHost.h') {
    $text = [IO.File]::ReadAllText((Join-Path $repo "src/shared/$hdr"))
    Assert ($text -notmatch '(?i)#\s*include\s*[<"]windows\.h[>"]') "$hdr stays free of <windows.h>."
}

# Verify x86 bool ABI safety in SatelliteRtsHost.cpp inline asm (no test eax, eax after bool call).
$hostCpp = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/SatelliteRtsHost.cpp'))
$detour = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/EngineDetour.h'))
Assert ($hostCpp -notmatch '(?i)test\s+eax\s*,\s*eax') 'SatelliteRtsHost.cpp contains no unsafe test eax, eax.'
Assert ($detour -notmatch '(?i)test\s+eax\s*,\s*eax') 'EngineDetour.h contains no unsafe test eax, eax.'
Assert ($detour -match 'fxsave' -and $detour -match 'fxrstor') 'MidFunctionObserver6 preserves XMM/FPU state via fxsave/fxrstor.'

# Verify wiring across DllBase.cpp, UnitOrders.h, UnitOrders.cpp, and build.cmd.
$dll = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/DllBase.cpp'))
Assert ($dll -match [regex]::Escape('#include "SatelliteRtsHost.h"')) 'DllBase includes SatelliteRtsHost.h.'
Assert (([regex]::Matches($dll, [regex]::Escape('vrv::satrts::InstallHooks()'))).Count -eq 2) 'DllBase installs Satellite hooks in InitialSetup and Load.'
Assert (([regex]::Matches($dll, [regex]::Escape('vrv::satrts::RemoveHooks()'))).Count -eq 1) 'DllBase removes Satellite hooks in PostRun.'

Assert (([regex]::Matches($dll, [regex]::Escape('vrv::satmap::Install()'))).Count -eq 2 -and ([regex]::Matches($dll, [regex]::Escape('vrv::satmap::Remove()'))).Count -eq 1) 'DllBase installs the Satellite minimap turn with the Satellite hooks and removes it in PostRun (T-645).'
$minimap = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/SatelliteMinimapHost.cpp'))
Assert ($minimap -match [regex]::Escape('kRvaMapButton    = 0x4aa0e8') -and $minimap -match [regex]::Escape('kRvaClickPressed = 0x1a9858')) 'The minimap host shapes the native map button and its press gate (T-645 follow-up).'
Assert ($minimap -match [regex]::Escape('Bounds(g.turn') -and $minimap -match [regex]::Escape('Contains(g.turn')) 'The minimap host fits the button to the diamond box and refuses its empty corners.'
Assert ($minimap -match [regex]::Escape('ReleaseStuckMapCapture') -and $minimap -match [regex]::Escape('UpdateMapDrag(g.drag')) 'The minimap host releases stuck ICButton capture and guards map drags against released LMB / unfocused window (T-997).'
$ordersH = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/UnitOrders.h'))
Assert ($ordersH -match [regex]::Escape('vrv::satrts::WaypointPlanner m_Waypoints;')) 'UnitOrders owns WaypointPlanner m_Waypoints.'

$ordersCpp = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/UnitOrders.cpp'))
Assert ($ordersCpp -match [regex]::Escape('kTAIL_TAG26 = 0x51544E48')) 'UnitOrders defines SaveTail HNTQ tag (kTAIL_TAG26).'
Assert ($ordersCpp -match [regex]::Escape('TransferWaypoints(false)') -and $ordersCpp -match [regex]::Escape('TransferWaypoints(true)')) 'UnitOrders serializes and loads Satellite waypoints & control groups.'
Assert ($ordersCpp -match [regex]::Escape('WaypointPlanner::kNetTag')) 'UnitOrders handles NativeOrderStream tag 9 lockstep waypoint packets.'
Assert ($ordersCpp -match 'm_PocketKeyDown = down;\s*if\(fresh\b[^{}]*?!vrv::satrts::IsSatelliteActive\(\)[^{}]*?\)\s*\{') 'Portable Service Pod hotkey is blocked while Satellite View is active (T-997).'

$buildCmd = [IO.File]::ReadAllText((Join-Path $repo 'build.cmd'))
foreach ($name in 'SRC_Strategy02', 'SRC_Instant', 'SRC_deathmatch01', 'SRC_mpinstant', 'SRC_StratCTF') {
    Assert ($buildCmd -match "$name=.*shared\\SatelliteRtsHost\.cpp") "$name links shared\SatelliteRtsHost.cpp."
    Assert ($buildCmd -match "$name=.*shared\\SatelliteMinimapHost\.cpp") "$name links shared\SatelliteMinimapHost.cpp (T-645)."
}

# Verify exact Public 2.0.185 PE RVA signatures if the reference binary is present on disk.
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
    function Convert-RvaToOffset([uint32]$Rva) {
        for ($i = 0; $i -lt $numSec; $i++) {
            $s = $secTable + $i * 40
            $vSize = [BitConverter]::ToUInt32($bytes, $s + 8)
            $vAddr = [BitConverter]::ToUInt32($bytes, $s + 12)
            $rSize = [BitConverter]::ToUInt32($bytes, $s + 16)
            $rPtr  = [BitConverter]::ToUInt32($bytes, $s + 20)
            $span  = [Math]::Max($vSize, $rSize)
            if ($Rva -ge $vAddr -and $Rva -lt ($vAddr + $span)) {
                return [int]($rPtr + ($Rva - $vAddr))
            }
        }
        return -1
    }
    foreach ($rva in 0x117c7b, 0x19f9bb) {
        $off = Convert-RvaToOffset $rva
        Assert ($off -gt 0) ("RVA 0x{0:X} resolves in 2.0.185 PE." -f $rva)
        $sig = ($bytes[$off..($off+5)] | ForEach-Object { '{0:x2}' -f $_ }) -join ' '
        Assert ($sig -eq '55 8b ec 83 e4 f0') ("RVA 0x{0:X} matches 6-byte prologue (got $sig)." -f $rva)
    }
    $wasdOff = Convert-RvaToOffset 0x1958c4
    $expectedVa = [uint32]($imageBase + 0x8062e8)
    $actualOp0 = $bytes[$wasdOff]
    $actualOp1 = $bytes[$wasdOff + 1]
    $actualVa  = [BitConverter]::ToUInt32($bytes, $wasdOff + 2)
    Assert ($actualOp0 -eq 0x8A -and $actualOp1 -eq 0x0D -and $actualVa -eq $expectedVa) 'RVA 0x1958c4 matches mov cl, [image+0x8062e8].'
}

Write-Output "PASS: $checks Satellite RTS host, binary signature, and wiring checks"

# Native SatellitePanel uses its own VarSys scope, bypassing control.command.
& (Join-Path $PSScriptRoot 'Test-SatelliteLogout.ps1')

# Actual settings, context, camera, command and overlay bodies, with native
# engine/SDK boundaries isolated. Each runner executes Debug and Release.
& (Join-Path $PSScriptRoot 'Test-SatelliteSettings.ps1')
& (Join-Path $PSScriptRoot 'Test-SatelliteSettings.ps1') -InputHost
& (Join-Path $PSScriptRoot 'Test-SatelliteSettings.ps1') -NativeCameraHost
& (Join-Path $PSScriptRoot 'Test-SatelliteOrders.ps1')
