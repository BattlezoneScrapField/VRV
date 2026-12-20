<#
.SYNOPSIS
Records a Battlezone mission startup and idle run in a fresh VRV profile.
.DESCRIPTION
Runs the installed Workshop item or a supplied payload with an optional DLL
overlay. Native logs prove which mission entered RUN. Threshold-filtered native
warnings are reported separately from optional candidate CSV or DXGI samples.
The installed item and the player's normal profile are left alone.
.EXAMPLE
./Measure-VrvMission.ps1 whiteassnow.bzn
.EXAMPLE
./Measure-VrvMission.ps1 chilli.bzn -DllOverrideDir ../build/native -Trace
.EXAMPLE
./Measure-VrvMission.ps1 whiteassnow.bzn -LodOff -Dxgi
#>
[CmdletBinding()]
param(
    [Parameter(Position=0)]
    [ValidatePattern('^[a-zA-Z0-9_][a-zA-Z0-9_-]*\.bzn$')]
    [string]$Map = 'whiteassnow.bzn',
    [string]$GameDir = 'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R',
    [string]$ItemDir,
    [string]$DllOverrideDir,
    [ValidateRange(1,1800)]
    [int]$RunSeconds = 120,
    [ValidateRange(10,900)]
    [int]$StartupTimeoutSeconds = 180,
    [switch]$Trace,
    [switch]$Dxgi,
    [switch]$LodOff,
    [switch]$KillfeedOff,
    [string]$WarmProfile,
    [string]$SourceCommit,
    [string]$ReferenceReport,
    [ValidateRange(0,100)]
    [double]$MaxRegressionPercent = 10
)

$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'VrvMissionProvenance.ps1')
$gameDir = (Resolve-Path -LiteralPath $GameDir).Path
$exe = Join-Path $gameDir 'battlezone2.exe'
$workshop = Join-Path (Split-Path (Split-Path $gameDir -Parent) -Parent) 'workshop/content/624970'
$itemId = '3820486276'
if (!$ItemDir) { $ItemDir = Join-Path $workshop $itemId }
$itemDir = (Resolve-Path -LiteralPath $ItemDir).Path
$cfgSource = Join-Path $itemDir "$itemId.cfg"
$versionFile = Join-Path $itemDir 'VRV Documents/VERSION'
$version = (Get-Content -LiteralPath $versionFile -TotalCount 1).Trim()
$profileRoot = Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games/Battlezone Combat Commander'

if (!(Test-Path -LiteralPath $exe -PathType Leaf)) { throw "Game executable not found: $exe" }
if (Get-Process battlezone2 -ErrorAction SilentlyContinue) { throw 'Battlezone is already running.' }

$id = [guid]::NewGuid().ToString('N')
$profileName = "VRVPerf-$id"
if ($WarmProfile) {
    if ($WarmProfile -notmatch '^VRVPerf-[0-9a-f]{32}$') { throw 'WarmProfile must name a prior isolated benchmark profile.' }
    $profileName = $WarmProfile
}
$profile = Join-Path $profileRoot $profileName
$runDir = Join-Path (Split-Path $PSScriptRoot -Parent) "build/performance/VRVPerf-$id"
if ($WarmProfile) {
    $priorProfile = Get-Item -LiteralPath $profile
    if (!$priorProfile.PSIsContainer -or ($priorProfile.Attributes -band [IO.FileAttributes]::ReparsePoint)) {
        throw 'WarmProfile must be an existing benchmark directory.'
    }
}
$cfgName = "VRV_PERF_$id.cfg"
$cfgPath = Join-Path $gameDir $cfgName
$cfg = [IO.File]::ReadAllText($cfgSource)
$profileDirective = 'AppendToMyDocs("VRV")'
if (!$cfg.Contains($profileDirective)) { throw "Cannot isolate the profile in $cfgSource" }
$cfg = $cfg.Replace($profileDirective, ('AppendToMyDocs("' + $profileName + '")'))
foreach ($part in @('VRV','Maps','Catalogue')) {
    $cfg = $cfg.Replace(('AddLocalWorkshopDirRecurse("' + $part + '")'),
        ('AddDirRecurse("' + (Join-Path $itemDir $part) + '")'))
}

$dlls = @{}
$loadedDlls = @()
$toolhelpDlls = @()
$enumerationComplete = $false
$missions = Join-Path $itemDir 'VRV/Missions'
Get-ChildItem -LiteralPath $missions -Filter '*.dll' -File | ForEach-Object {
    $dlls[$_.Name] = @{ source = $_.FullName; sha256 = (Get-FileHash -LiteralPath $_.FullName).Hash }
}
if ($DllOverrideDir) {
    $overlay = Join-Path $runDir 'overlay'
    $inputs = @(Get-ChildItem -LiteralPath $DllOverrideDir -Filter '*.dll' -File |
        Where-Object { $dlls.ContainsKey($_.Name) })
    if (!$inputs.Count) { throw "No matching mission DLLs in $DllOverrideDir" }
    if (!$cfg.Contains('EnableAddonMods();')) { throw 'Cannot mount the candidate DLL overlay.' }
    New-Item -ItemType Directory -Path $overlay | Out-Null
    foreach ($dll in $inputs) {
        $dest = Join-Path $overlay $dll.Name
        Copy-Item -LiteralPath $dll.FullName -Destination $dest
        $dlls[$dll.Name] = @{ source = $dll.FullName; sha256 = (Get-FileHash -LiteralPath $dest).Hash }
    }
    $cfg = $cfg.Replace('EnableAddonMods();', ('AddDirRecurse("' + $overlay + '"); EnableAddonMods();'))
}

$maps = foreach ($root in @('VRV','Maps','Catalogue') | ForEach-Object { Join-Path $itemDir $_ }) {
    if (Test-Path -LiteralPath $root) { Get-ChildItem -LiteralPath $root -Filter $Map -File -Recurse }
}
$mapCandidates = @(
    $cfg -split '\r?\n' | ForEach-Object {
        if ($_ -match 'AddDirRecurse\("@workshop\\([^"]+)"\)') {
            $root = Join-Path $workshop $Matches[1]
            if (Test-Path -LiteralPath $root) { $maps += Get-ChildItem -LiteralPath $root -Filter $Map -File -Recurse }
        }
    }
    foreach ($root in @((Join-Path $gameDir 'bz2r_res'),(Join-Path $profile 'addon'))) {
        if (Test-Path -LiteralPath $root) { $maps += Get-ChildItem -LiteralPath $root -Filter $Map -File -Recurse }
    }
    $maps | Sort-Object FullName -Unique | ForEach-Object {
        $catalogueMarker = $_.Length -lt 128 -and ([IO.File]::ReadAllText($_.FullName)).StartsWith('// VRV catalogue marker.')
        @{ path = $_.FullName; sha256 = (Get-FileHash -LiteralPath $_.FullName).Hash; catalogueMarker = $catalogueMarker }
    }
)
$geometry = @($mapCandidates | Where-Object { !$_.catalogueMarker })
$mapIdentity = if (($geometry.sha256 | Sort-Object -Unique | Measure-Object).Count -eq 1) {
    @{ sha256 = $geometry[0].sha256; matchingPaths = @($geometry.path) }
}

$addon = Join-Path $profile 'addon'
New-Item -ItemType Directory -Force -Path $runDir,$addon | Out-Null
function Get-PackagedDefault ([string]$Target) {
    $lists = @(Get-ChildItem -LiteralPath (Join-Path $itemDir 'VRV') -Filter 'vrv_defaults.list' -File -Recurse)
    foreach ($list in $lists) {
        foreach ($line in Get-Content -LiteralPath $list.FullName) {
            $parts = $line.Split('|',2)
            if ($parts.Length -eq 2 -and $parts[1].Replace('\','/') -ieq $Target) {
                if ($parts[0] -notmatch '^vrv_defaults_\d+\.bin$') { throw "Invalid packaged default for $Target." }
                return Join-Path $list.DirectoryName $parts[0]
            }
        }
    }
    throw "Packaged default missing for $Target."
}

$localPrefs = Join-Path $addon 'LocalPrefs.ini'
if (!$WarmProfile) {
    # This file marks an existing profile to the defaults importer while it
    # still fills missing files. Keep the package contents byte-for-byte.
    Copy-Item -LiteralPath (Get-PackagedDefault 'VRV-prefs.txt') -Destination (Join-Path $profile 'VRV-prefs.txt')
    $localText = [IO.File]::ReadAllText((Get-PackagedDefault 'addon/LocalPrefs.ini'))
    $pauseOption = '(?im)^\s*PauseSPOnAlttab\s*=.*$'
    if ($localText -match $pauseOption) { $localText = $localText -replace $pauseOption,'PauseSPOnAlttab = false' }
    else { $localText = $localText -replace '(?im)^\[UserPrefs\]\s*$',"[UserPrefs]`r`nPauseSPOnAlttab = false" }
    [IO.File]::WriteAllText($localPrefs, $localText, [Text.Encoding]::ASCII)
}
[IO.File]::WriteAllText($cfgPath, $cfg, [Text.UTF8Encoding]::new($false))
$cfgHash = (Get-FileHash -LiteralPath $cfgPath).Hash
if ($LodOff) {
    $prefsPath = Join-Path $profile 'VRV-preferences.txt'
    $sourcePrefs = if (Test-Path -LiteralPath $prefsPath) { $prefsPath } else { Get-PackagedDefault 'VRV-preferences.txt' }
    $prefs = [IO.File]::ReadAllText($sourcePrefs)
    if ($prefs -notmatch '(?m)^vrv\.lod \d+\r?$') { throw "Packaged settings do not specify LOD: $sourcePrefs" }
    [IO.File]::WriteAllText($prefsPath, ($prefs -replace '(?m)^vrv\.lod \d+', 'vrv.lod 0'), [Text.Encoding]::ASCII)
}
if ($KillfeedOff) {
    $settingsPath = Join-Path $profile 'Killfeed/settings.txt'
    $sourceSettings = if (Test-Path -LiteralPath $settingsPath) { $settingsPath } else { Get-PackagedDefault 'Killfeed/settings.txt' }
    $settings = [IO.File]::ReadAllText($sourceSettings)
    if ($settings -notmatch '(?m)^enabled=[01]\r?$') { throw "Packaged settings do not specify the Killfeed master switch: $sourceSettings" }
    New-Item -ItemType Directory -Force -Path (Split-Path $settingsPath -Parent) | Out-Null
    [IO.File]::WriteAllText($settingsPath, ($settings -replace '(?m)^enabled=[01]', 'enabled=0'), [Text.Encoding]::ASCII)
}
Copy-Item -LiteralPath $cfgPath -Destination $runDir
$appId = Join-Path $gameDir 'steam_appid.txt'
$appIdBytes = [Text.Encoding]::ASCII.GetBytes("624970`r`n")
$createdAppId = $false
$game = $null
$ownedPids = @()
$nativeLog = $null
$runMarker = $null
$observedRun = $null
$runPid = $null
$processStarted = $null
$failure = $null
$completed = $false
$forcedExit = $false
$exitCode = $null
$etlStarted = $false
$buffersLost = $null
$etlSession = "VRVPerf-$id"
$etlPath = Join-Path $runDir 'DXGI.etl'
$cfgToken = '(?:^|[\s"])' + [regex]::Escape($cfgName) + '(?:$|[\s"])'

if (-not ('VrvModules' -as [type])) {
Add-Type @"
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
public static class VrvModules {
    [StructLayout(LayoutKind.Sequential, CharSet=CharSet.Unicode)] struct MODULEENTRY32W {
        public uint dwSize, th32ModuleID, th32ProcessID, GlblcntUsage, ProccntUsage;
        public IntPtr modBaseAddr; public uint modBaseSize; public IntPtr hModule;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst=256)] public string szModule;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst=260)] public string szExePath;
    }
    [DllImport("kernel32.dll", SetLastError=true)] static extern IntPtr CreateToolhelp32Snapshot(uint flags, uint pid);
    [DllImport("kernel32.dll", CharSet=CharSet.Unicode)] static extern bool Module32FirstW(IntPtr snap, ref MODULEENTRY32W e);
    [DllImport("kernel32.dll", CharSet=CharSet.Unicode)] static extern bool Module32NextW(IntPtr snap, ref MODULEENTRY32W e);
    [DllImport("kernel32.dll")] static extern bool CloseHandle(IntPtr h);
    // TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32: the 32-bit modules of a WOW64 process too.
    public static string[] List(int pid) {
        var list = new List<string>();
        IntPtr snap = CreateToolhelp32Snapshot(0x18, (uint)pid);
        if (snap == IntPtr.Zero || snap == new IntPtr(-1)) return list.ToArray();
        try {
            var e = new MODULEENTRY32W(); e.dwSize = (uint)Marshal.SizeOf(typeof(MODULEENTRY32W));
            for (bool ok = Module32FirstW(snap, ref e); ok; ok = Module32NextW(snap, ref e)) list.Add(e.szExePath);
        } finally { CloseHandle(snap); }
        return list.ToArray();
    }
}
"@
}

# VRV-815: the provenance banners of one VRV.log that belong to one game
# process. A banner carries pid= since T-1112; an older banner without it is
# attributable only in a fresh benchmark profile (no earlier session wrote
# that log). The module path may contain spaces; the sha256 must be complete.
function Read-ProvenanceModules ([string]$LogPath, [int]$ProcessId, [bool]$FreshProfile) {
    if (!(Test-Path -LiteralPath $LogPath)) { return @() }
    $bound = [Collections.Generic.List[object]]::new()
    $unbound = [Collections.Generic.List[object]]::new()
    foreach ($line in [IO.File]::ReadAllLines($LogPath)) {
        if ($line -notmatch '^VRV provenance: .*? module=(.+?) sha256=([0-9A-Fa-f]{64})(?= )') { continue }
        $entry = @{ path = $Matches[1]; sha256 = $Matches[2].ToUpperInvariant(); leaf = (Split-Path -Leaf $Matches[1]) }
        if ($line -match ' pid=(\d+)\s*$') {
            if ([int]$Matches[1] -eq $ProcessId) { $entry.source = 'provenance-pid'; $entry.pid = [int]$Matches[1]; $bound.Add($entry) }
        } elseif ($FreshProfile) {
            $entry.source = 'provenance-fresh-profile'; $unbound.Add($entry)
        }
    }
    if ($bound.Count) { return $bound.ToArray() }
    return $unbound.ToArray()
}

function Find-OwnedGame {
    Get-CimInstance Win32_Process -Filter "Name='battlezone2.exe'" |
        Where-Object {
            $_.ExecutablePath -ieq $exe -and $_.CreationDate -ge $started.AddSeconds(-1) -and $_.CommandLine -match $cfgToken
        } | Select-Object -First 1 |
        ForEach-Object { Get-Process -Id $_.ProcessId -ErrorAction SilentlyContinue }
}

function Find-RunMarker ([string[]]$Lines) {
    $loaded = $null
    foreach ($line in $Lines) {
        if ($line -match 'Loaded from file (.+\.bzn)\s*$') { $loaded = $Matches[1] }
        if ($loaded -ieq $Map -and $line -match '\|\s*(\d+)\s*\|\[Mission\] Entering run code \[RUN\]') {
            return [long]$Matches[1]
        }
    }
    return $null
}

Write-Host "Evidence directory: $runDir"
$started = Get-Date
try {
    if (Get-Process battlezone2 -ErrorAction SilentlyContinue) { throw 'Battlezone started before this run.' }
    if (Test-Path -LiteralPath $appId) {
        if ([IO.File]::ReadAllText($appId).Trim() -ne '624970') { throw 'Existing steam_appid.txt differs.' }
    } else {
        $stream = [IO.File]::Open($appId,[IO.FileMode]::CreateNew,[IO.FileAccess]::Write,[IO.FileShare]::Read)
        try {
            $createdAppId = $true
            $stream.Write($appIdBytes,0,$appIdBytes.Length)
        } finally { $stream.Dispose() }
    }
    if ($Dxgi) {
        $null = & logman.exe start $etlSession -p '{CA11C036-0102-4A2D-A6AD-F03CFED5D3C9}' 0x8000000000000002 0x5 -o $etlPath -ets
        if ($LASTEXITCODE) { throw 'Could not start the DXGI ETW session.' }
        $etlStarted = $true
    }
    $oldTrace = $env:VRV_PERF_CAPTURE
    if ($Trace) { $env:VRV_PERF_CAPTURE = [string]$RunSeconds } else { $env:VRV_PERF_CAPTURE = $null }
    try {
        $game = Start-Process -FilePath $exe -WorkingDirectory $gameDir -ArgumentList @($Map,'/nointro','/config',$cfgName) -WindowStyle Normal -PassThru
    } finally { $env:VRV_PERF_CAPTURE = $oldTrace }
    $ownedPids += $game.Id
    $handoffUntil = $started.AddSeconds(25)
    while ($true) {
        $now = Get-Date
        $game.Refresh()
        if ($game.HasExited) {
            $successor = Find-OwnedGame
            if ($successor) {
                $game = $successor
                $ownedPids += $game.Id
            } elseif ($observedRun -or $now -ge $handoffUntil) {
                throw 'Owned game exited before the sampling window finished.'
            }
        }
        if (!$observedRun) {
            if (!$nativeLog) {
                $nativeLog = Get-ChildItem -LiteralPath $profile,$profileRoot -Filter 'Battlezone*.log' -File |
                    Where-Object {
                        $_.LastWriteTime -ge $started.AddSeconds(-1) -and
                            (Select-String -LiteralPath $_.FullName -SimpleMatch $cfgName -Quiet -ErrorAction SilentlyContinue)
                    } | Select-Object -First 1
            }
            if ($nativeLog) {
                $runMarker = Find-RunMarker @(Get-Content -LiteralPath $nativeLog.FullName -ErrorAction SilentlyContinue)
                if ($null -ne $runMarker) {
                    $observedRun = Get-Date
                    $runPid = $game.Id
                    $processStarted = $game.StartTime
                    Write-Host "$Map entered RUN in PID $($game.Id), native elapsed time $runMarker ms."
                    # VRV-815: Process.Modules lists only 64-bit modules of the
                    # 32-bit game from 64-bit PowerShell (it came back empty).
                    # A Toolhelp32 snapshot with TH32CS_SNAPMODULE32 lists the
                    # game's own modules. VRV.log is not read while the game
                    # writes it; its provenance line is checked after exit.
                    $modules = @([VrvModules]::List($game.Id))
                    # An empty list is a failed/partial snapshot, not proof the
                    # game loaded nothing: such a run cannot rely on it alone.
                    $enumerationComplete = $modules.Count -gt 0
                    $toolhelpDlls = @($modules | Where-Object {
                            $dlls.ContainsKey((Split-Path -Leaf $_))
                        } | ForEach-Object {
                            $leaf = Split-Path -Leaf $_
                            $name = @($dlls.Keys | Where-Object { $_ -ieq $leaf })[0]
                            @{ name = $name; path = $_; sha256 = (Get-FileHash -LiteralPath $_).Hash; source = 'toolhelp32'; pid = [long]$game.Id; session = $profileName }
                        })
                    $loadedDlls = $toolhelpDlls
                }
            }
            if (!$observedRun -and $now -ge $started.AddSeconds($StartupTimeoutSeconds)) {
                throw "No native RUN marker for $Map within $StartupTimeoutSeconds seconds."
            }
        } elseif ($now -ge $observedRun.AddSeconds($RunSeconds + $(if ($Trace -or $Dxgi) { 5 } else { 0 }))) {
            $completed = $true
            break
        }
        Start-Sleep -Milliseconds 500
    }
} catch {
    $failure = $_.Exception.Message
} finally {
    if ($game) {
        $game.Refresh()
        if (!$game.HasExited) {
            $null = $game.CloseMainWindow()
            if (!$game.WaitForExit(16000)) {
                $forcedExit = $true
                Stop-Process -InputObject $game -Force
                $null = $game.WaitForExit(5000)
            }
        }
        if ($game.HasExited) { $exitCode = $game.ExitCode }
    }
    $stillLive = Find-OwnedGame
    if (!$stillLive -and $observedRun -and $game.HasExited -and (Test-Path -LiteralPath $cfgPath) -and
        (Get-FileHash -LiteralPath $cfgPath).Hash -eq $cfgHash) {
        Remove-Item -LiteralPath $cfgPath
    }
    if ($createdAppId -and !$stillLive -and !(Get-Process battlezone2 -ErrorAction SilentlyContinue) -and
        [Convert]::ToBase64String([IO.File]::ReadAllBytes($appId)) -eq [Convert]::ToBase64String($appIdBytes)) {
        Remove-Item -LiteralPath $appId
    }
    if ($etlStarted) {
        $status = @(& logman.exe query $etlSession -ets)
        if (($status -join "`n") -match 'Buffers Lost:\s*(\d+)') { $buffersLost = [long]$Matches[1] }
        $null = & logman.exe stop $etlSession -ets
        if ($LASTEXITCODE -and !$failure) { $failure = 'Could not finalize the DXGI ETW session.' }
    }
}

if ($stillLive) { throw "Owned game remains live. Evidence and isolated config kept at $runDir and $cfgPath." }
Get-ChildItem -LiteralPath $profile -Filter 'VRV*.log' -File | Copy-Item -Destination $runDir
$nativeLog = Get-ChildItem -LiteralPath $profile,$profileRoot -Filter 'Battlezone*.log' -File |
    Where-Object {
        $_.LastWriteTime -ge $started.AddSeconds(-1) -and
            (Select-String -LiteralPath $_.FullName -SimpleMatch $cfgName -Quiet -ErrorAction SilentlyContinue)
    } | Select-Object -First 1
$nativeLines = @()
if ($nativeLog) {
    $nativeCopy = Join-Path $runDir 'Battlezone.log'
    Copy-Item -LiteralPath $nativeLog.FullName -Destination $nativeCopy
    $nativeLines = @(Get-Content -LiteralPath $nativeCopy)
}
# VRV-815 + P0-01: the copied VRV.log's banner for the owned mission process.
# The complete acceptance decision (Get-MissionProvenanceDecision) requires the
# scenario-specific mission DLL from the map's BZN at the arm's expected hash;
# an auxiliary module alone (VrvPrepare.dll) never satisfies mission provenance.
$provenanceDlls = @()
if ($runPid) {
    $provenanceDlls = @(Read-ProvenanceModules (Join-Path $runDir 'VRV.log') $runPid (!$WarmProfile) | ForEach-Object {
        $p = $_
        $name = @($dlls.Keys | Where-Object { $_ -ieq $p.leaf })[0]
        if ($name) { @{ name = $name; leaf = $name.ToLowerInvariant(); path = $p.path; sha256 = $p.sha256; source = $p.source; pid = $p.pid; session = $profileName } }
    })
}
$mapMissionDll = $null
if (@($geometry).Count -gt 0) { $mapMissionDll = Get-BznMissionDll $geometry[0].path }
$armHashes = @{}
foreach ($key in $dlls.Keys) { $armHashes[$key.ToLowerInvariant()] = ([string]$dlls[$key].sha256).ToUpperInvariant() }
$missionDecision = Get-MissionProvenanceDecision -MapDll $mapMissionDll -ArmHashes $armHashes `
    -Toolhelp $toolhelpDlls -Provenance $provenanceDlls `
    -MissionPid $(if ($runPid) { [long]$runPid } else { 0 }) -FreshProfile (!$WarmProfile) `
    -Completed $completed -CaptureComplete $true -EnumerationComplete $enumerationComplete -Session $profileName
if (!$loadedDlls.Count) { $loadedDlls = $provenanceDlls }
$loadedDllEvidence = @($loadedDlls | ForEach-Object { $_.source } | Sort-Object -Unique)

$slow = [System.Collections.Generic.List[long]]::new()
$startupSlow = [System.Collections.Generic.List[long]]::new()
$catchup = 0
$missionTransitions = @()
$display = $null
$msaa = $null
foreach ($line in $nativeLines) {
    if ($null -eq $runMarker -or $line -notmatch '\|\s*(\d+)\s*\|') { continue }
    $elapsed = [long]$Matches[1] - $runMarker
    if ($elapsed -lt 0 -and $line -match 'Active Resolution .*MSAA (\d+)') { $msaa = [int]$Matches[1] }
    if ($elapsed -lt 0 -and $line -match 'Display changed to (\d+x\d+ \(\w+\))') { $display = $Matches[1] }
    if ($elapsed -gt $RunSeconds * 1000) { continue }
    if ($line -match 'Program took (\d+)ms for .*render cycle') {
        $warningMs = [long]$Matches[1]
        if ($elapsed -lt $warningMs) { $startupSlow.Add($warningMs) } else { $slow.Add($warningMs) }
    }
    if ($elapsed -le 0) { continue }
    if ($line -match 'Updated \d+ turns at once') { ++$catchup }
    if ($line -match '\[Mission\] Entering run code \[([^\]]+)\]') {
        $missionTransitions += @{ state = $Matches[1]; elapsedMs = $elapsed }
    }
}

function Get-Percentile ([long[]]$SortedValues, [double]$Percentile) {
    $index = [int][Math]::Ceiling($SortedValues.Count * $Percentile) - 1
    return $SortedValues[$index] / 1000.0
}

function Read-DxgiCapture ([string]$NativeName, [long]$RunElapsed, [int]$MissionProcessId) {
    if ($NativeName -notmatch '^Battlezone(?:-Crashed)? (\d{4}-\d{2}-\d{2} \d{2}\.\d{2}\.\d{2}\.\d{4})\.log$') {
        throw 'Cannot align DXGI timestamps with the native log.'
    }
    $logBase = [datetime]::ParseExact($Matches[1],'yyyy-MM-dd HH.mm.ss.ffff',[Globalization.CultureInfo]::InvariantCulture,
        [Globalization.DateTimeStyles]::AssumeLocal).ToUniversalTime()
    $begin = $logBase.AddMilliseconds($RunElapsed)
    $end = $begin.AddSeconds($RunSeconds)
    $xpath = "*[System[Execution[@ProcessID=$MissionProcessId] and (EventID=42 or EventID=43)]]"
    $query = [Diagnostics.Eventing.Reader.EventLogQuery]::new($etlPath,[Diagnostics.Eventing.Reader.PathType]::FilePath,$xpath)
    $reader = [Diagnostics.Eventing.Reader.EventLogReader]::new($query)
    $pending = @{}
    $chains = [Collections.Generic.HashSet[long]]::new()
    $frames = [Collections.Generic.List[object]]::new()
    $previous = $null
    $unpaired = 0
    $seenBeforeWindow = $false
    $seenAfterWindow = $false
    try {
        while ($event = $reader.ReadEvent()) {
            try {
                if ($event.ProviderName -ne 'Microsoft-Windows-DXGI') { continue }
                $now = $event.TimeCreated.ToUniversalTime()
                $thread = $event.ThreadId
                if ($event.Id -eq 42) {
                    if ($pending.ContainsKey($thread) -and $now -ge $begin -and $now -le $end) { ++$unpaired }
                    $pending[$thread] = @{ start = $now; flags = [long]$event.Properties[1].Value; swapChain = [long]$event.Properties[0].Value }
                    continue
                }
                $call = $pending[$thread]
                $pending.Remove($thread)
                if (!$call) {
                    if ($now -ge $begin -and $now -le $end) { ++$unpaired }
                    continue
                }
                # PresentTest probes and non-S_OK returns are not rendered frames.
                if (($call.flags -band 1) -or [int]$event.Properties[0].Value -ne 0) { continue }
                if ($now -lt $begin) { $seenBeforeWindow = $true; continue }
                if ($now -gt $end) { $seenAfterWindow = $true; break }
                $null = $chains.Add($call.swapChain)
                if ($previous) {
                    $frames.Add([pscustomobject]@{
                        elapsed_us = [long](($now - $begin).Ticks / 10)
                        frame_us = [long](($now - $previous).Ticks / 10)
                        present_us = [long](($now - $call.start).Ticks / 10)
                    })
                }
                $previous = $now
            } finally { $event.Dispose() }
        }
    } finally { $reader.Dispose() }
    $frames | Export-Csv -LiteralPath (Join-Path $runDir 'DXGI-frames.csv') -NoTypeInformation
    return @{
        rows = $frames
        swapChains = $chains.Count
        unpairedEvents = $unpaired
        buffersLost = $buffersLost
        windowCovered = $seenBeforeWindow -and $seenAfterWindow
    }
}

function Measure-Frames ($Rows) {
    $frameUs = [long[]]($Rows | ForEach-Object { [long]$_.frame_us } | Where-Object { $_ -gt 0 })
    if (!$frameUs.Count) { return $null }
    $sum = ($frameUs | Measure-Object -Sum).Sum
    $presentUs = [long[]]($Rows | ForEach-Object { [long]$_.present_us })
    [Array]::Sort($frameUs)
    [Array]::Sort($presentUs)
    return [ordered]@{
        samples = $frameUs.Count
        sampledSeconds = $sum / 1000000.0
        fps = $frameUs.Count * 1000000.0 / $sum
        p50Ms = Get-Percentile $frameUs 0.50
        p95Ms = Get-Percentile $frameUs 0.95
        p99Ms = Get-Percentile $frameUs 0.99
        maxMs = $frameUs[-1] / 1000.0
        presentP95Ms = Get-Percentile $presentUs 0.95
    }
}

function Read-CandidateCapture ([string]$Path) {
    $rows = @(Import-Csv -LiteralPath $Path)
    if (!$rows.Count) { throw 'Candidate timing CSV is empty.' }
    $elapsed = 0L
    foreach ($row in $rows) {
        if ($row.elapsed_us -notmatch '^\d+$' -or $row.frame_us -notmatch '^\d+$' -or $row.present_us -notmatch '^\d+$') {
            throw 'Invalid timestamp in candidate timing CSV.'
        }
        $time = [long]$row.elapsed_us
        $interval = [long]$row.frame_us
        if ($time -le $elapsed -or [Math]::Abs($time - $elapsed - $interval) -gt 1) {
            throw 'Candidate timing CSV is missing or reorders frame intervals.'
        }
        $elapsed = $time
    }
    return @{ rows = $rows; elapsed = $elapsed }
}

$frameMetrics = $null
$dxgiMetrics = $null
$dxgiStatus = $null
$candidateElapsed = $null
$traceFiles = @(Get-ChildItem -LiteralPath $profile -Filter "VRV-performance-$runPid-*.csv" -File |
    Where-Object { $_.LastWriteTime -ge $started })
if ($traceFiles.Count -eq 1) {
    $csvItem = $traceFiles[0]
    Copy-Item -LiteralPath $csvItem.FullName -Destination $runDir
    try {
        $capture = Read-CandidateCapture (Join-Path $runDir $csvItem.Name)
        $frameMetrics = Measure-Frames $capture.rows
        $candidateElapsed = $capture.elapsed
    } catch { if (!$failure) { $failure = $_.Exception.Message } }
}
if ($etlStarted -and $completed -and $nativeLog) {
    try {
        $capture = Read-DxgiCapture $nativeLog.Name $runMarker $runPid
        $dxgiMetrics = Measure-Frames $capture.rows
        $dxgiStatus = $capture
        $dxgiStatus.Remove('rows')
    } catch { if (!$failure) { $failure = $_.Exception.Message } }
}

$report = [ordered]@{
    format = 1
    scenario = 'direct-map-idle'
    cache = $(if ($WarmProfile) { 'previous benchmark profile' } else { 'fresh profile' })
    map = $Map
    mapCandidates = $mapCandidates
    mapIdentity = $mapIdentity
    game = @{ path = $exe; version = (Get-Item -LiteralPath $exe).VersionInfo.FileVersion; sha256 = (Get-FileHash -LiteralPath $exe).Hash }
    system = @{
        cpu = @(Get-CimInstance Win32_Processor | Select-Object -ExpandProperty Name)
        gpu = @(Get-CimInstance Win32_VideoController | Select-Object -ExpandProperty Name)
        displayAtRun = $display
        msaa = $msaa
        graphicsLog = @($nativeLines | Where-Object { $_ -match 'MSAA|resolution|video adapter|display mode|back buffer' })
    }
    requestedLodOff = [bool]$LodOff
    requestedKillfeedOff = [bool]$KillfeedOff
    workshop = @{ id = $itemId; version = $version; path = $itemDir; configSha256 = (Get-FileHash -LiteralPath $cfgSource).Hash }
    sourceCommit = $(if ($SourceCommit) { $SourceCommit })
    mountedDllCandidates = $dlls
    loadedDlls = $loadedDlls
    loadedDllEvidence = $loadedDllEvidence
    provenanceDlls = $provenanceDlls
    mapMissionDll = $mapMissionDll
    missionProvenance = $missionDecision
    profile = $profile
    pids = $ownedPids
    missionPid = $runPid
    missionProcessStartedUtc = $(if ($processStarted) { $processStarted.ToUniversalTime().ToString('o') })
    launchedUtc = $started.ToUniversalTime().ToString('o')
    engineRunMarkerMs = $runMarker
    nativeLogName = $(if ($nativeLog) { $nativeLog.Name })
    requestedSampleSeconds = $RunSeconds
    completed = $completed
    uninterruptedMission = $completed -and !$missionTransitions.Count
    failure = $failure
    forcedExit = $forcedExit
    exitCode = $exitCode
    slowRenderWarningsMs = $slow.ToArray()
    startupOrCrossingRenderWarningsMs = $startupSlow.ToArray()
    simulationCatchups = $catchup
    missionTransitions = $missionTransitions
    frameMetrics = $frameMetrics
    candidateElapsedUs = $candidateElapsed
    dxgiMetrics = $dxgiMetrics
    dxgiStatus = $dxgiStatus
}

if (!$failure -and !$mapIdentity) { $failure = 'The loaded BZN hash could not be resolved from the mounted geometry.' }
if (!$failure -and !$missionDecision.ok) { $failure = "Mission provenance rejected ($($missionDecision.code)): $($missionDecision.detail)" }
if (!$failure -and $missionTransitions.Count) { $failure = 'Mission RUN was interrupted during the sampling window.' }
if (!$failure -and $Trace -and !$frameMetrics) { $failure = 'Expected one nonempty timing CSV for the owned mission PID.' }
if (!$failure -and $Trace -and $candidateElapsed -lt $RunSeconds * 1000000) {
    $failure = "Candidate timing is partial or capped ($candidateElapsed microseconds of $RunSeconds seconds)."
}
if (!$failure -and $Dxgi -and (!$dxgiMetrics -or !$dxgiStatus.windowCovered -or $dxgiStatus.swapChains -ne 1 -or
        $dxgiStatus.unpairedEvents -or $dxgiStatus.buffersLost -ne 0)) {
    $failure = 'DXGI timing does not cover the sampling window with one complete swap chain.'
}
if (!$failure -and $LodOff -and !(Select-String -LiteralPath (Join-Path $runDir 'VRV.log') -SimpleMatch "LOD models: off in the player's settings" -Quiet)) {
    $failure = 'The mission did not confirm LOD off.'
}
if (!$failure -and $KillfeedOff -and !(Select-String -LiteralPath (Join-Path $runDir 'VRV.log') -SimpleMatch 'Killfeed settings: master=0' -Quiet)) {
    $failure = 'The mission did not confirm Killfeed off.'
}
foreach ($module in $loadedDlls) {
    if (!$failure -and $dlls.ContainsKey($module.name) -and $module.sha256 -ne $dlls[$module.name].sha256) { $failure = "Loaded DLL hash differs: $($module.name)." }
}
$report.failure = $failure

if ($ReferenceReport -and !$failure) {
    $reference = Get-Content -LiteralPath $ReferenceReport -Raw | ConvertFrom-Json
    $measured = if ($Dxgi) { $dxgiMetrics } else { $frameMetrics }
    $compared = if ($Dxgi) { $reference.dxgiMetrics } else { $reference.frameMetrics }
    if (!$completed -or !$reference.completed -or $reference.failure -or !$measured -or !$compared -or
        $reference.format -ne $report.format -or $reference.map -ine $Map -or $reference.cache -ne $report.cache -or
        $reference.requestedLodOff -ne $report.requestedLodOff -or $reference.requestedKillfeedOff -ne $report.requestedKillfeedOff -or
        $missionTransitions.Count -or $reference.missionTransitions.Count -or
        $reference.requestedSampleSeconds -ne $RunSeconds -or $reference.game.sha256 -ne $report.game.sha256 -or
        $reference.workshop.configSha256 -ne $report.workshop.configSha256 -or
        $reference.system.displayAtRun -ne $report.system.displayAtRun -or $reference.system.msaa -ne $report.system.msaa -or
        $reference.mapIdentity.sha256 -ne $mapIdentity.sha256 -or
        (@($reference.system.cpu) -join '|') -ne (@($report.system.cpu) -join '|') -or
        (@($reference.system.gpu) -join '|') -ne (@($report.system.gpu) -join '|')) {
        $failure = 'Reference comparison requires matching map, game, configuration, hardware and measured runs.'
    } else {
        $p95Change = ($measured.p95Ms / $compared.p95Ms - 1) * 100
        $p99Change = ($measured.p99Ms / $compared.p99Ms - 1) * 100
        $report.comparison = @{ p95ChangePercent = $p95Change; p99ChangePercent = $p99Change; maxRegressionPercent = $MaxRegressionPercent }
        if ([Math]::Max($p95Change,$p99Change) -gt $MaxRegressionPercent) { $failure = 'Measured frame-time regression exceeds the reference limit.' }
    }
    $report.failure = $failure
}

$reportPath = Join-Path $runDir 'report.json'
$report | ConvertTo-Json -Depth 7 | Set-Content -LiteralPath $reportPath -Encoding utf8
Write-Output $reportPath
if ($failure) { throw $failure }
