# VRV mission provenance — shared by the measurement tools and their tests.
#
# Wave I P0-01 (T-1114). A measured run is attributable to a build only when
# the actual scenario-specific mission DLL (the DLL named by the map's BZN,
# e.g. strategy02.dll for a strategy map or instant.dll for an Instant Action
# map) is evidenced at the arm's expected SHA-256. A recognized auxiliary
# module (VrvPrepare.dll) must never satisfy mission provenance on its own.
#
# The script is dot-sourced: it defines functions and has no side effects.

$script:VrvMissionModuleNames = @(
    'strategy02.dll', 'instant.dll', 'deathmatch01.dll', 'mpinstant.dll', 'stratctf.dll', 'vrvprepare.dll'
)
# The map-preparation/editor host every VRV package installs beside the
# scenario mission DLL. It is auxiliary evidence, never mission evidence.
$script:VrvAuxiliaryModuleName = 'vrvprepare.dll'

function Get-BznMissionDll {
    <#
    .SYNOPSIS
    The mission DLL leaf named by a BZN file, lower-cased, or $null.
    .DESCRIPTION
    A BZN carries its scenario DLL name as a length-prefixed ASCII string
    (dllName = strategy02.dll / instant.dll). The name appears exactly once in
    every benchmark map; more than one distinct DLL name, or none, is not a
    usable scenario identity and returns $null.
    #>
    [CmdletBinding()]
    param([Parameter(Mandatory)][string]$Path)
    if (!(Test-Path -LiteralPath $Path -PathType Leaf)) { return $null }
    $bytes = [IO.File]::ReadAllBytes($Path)
    $text = [Text.Encoding]::ASCII.GetString($bytes)
    $names = @([regex]::Matches($text, '(?i)([A-Za-z0-9_]+\.dll)') |
        ForEach-Object { $_.Groups[1].Value.ToLowerInvariant() } | Sort-Object -Unique)
    if ($names.Count -ne 1) { return $null }
    return $names[0]
}

function Get-ExpectedMissionModules {
    <#
    .SYNOPSIS
    The expected module set for one mission type, or $null when the name is
    not a known VRV mission DLL.
    .DESCRIPTION
    required  - the scenario-specific mission DLL that must be evidenced;
    auxiliary - modules that may accompany it and are checked when present.
    #>
    [CmdletBinding()]
    param([Parameter(Mandatory)][AllowEmptyString()][string]$MissionDll)
    $leaf = (($MissionDll -split '[\\/]')[-1]).ToLowerInvariant()
    if ($leaf -eq $script:VrvAuxiliaryModuleName) {
        return @{ mission = $leaf; required = @($leaf); auxiliary = @() }
    }
    if ($leaf -in @('strategy02.dll', 'instant.dll', 'deathmatch01.dll', 'mpinstant.dll', 'stratctf.dll')) {
        return @{ mission = $leaf; required = @($leaf); auxiliary = @($script:VrvAuxiliaryModuleName) }
    }
    return $null
}

function Get-MissionProvenanceDecision {
    <#
    .SYNOPSIS
    The complete acceptance decision for one measured run's mission evidence.
    .DESCRIPTION
    Combines the live Toolhelp32 module list, the VRV.log provenance records
    (pid-bound, or unbound in a genuinely fresh profile) and the run's capture
    flags. Returns @{ ok; code; detail } - ok only when the scenario mission
    DLL is present with the arm's expected SHA-256 and every check passes.

    Toolhelp entries:   @{ leaf or name; sha256; source = 'toolhelp32' }
    Provenance entries: @{ leaf; sha256; source = 'provenance-pid' |
                          'provenance-fresh-profile'; pid; session }
    #>
    [CmdletBinding()]
    param(
        [Parameter(Mandatory)][AllowEmptyString()][string]$MapDll,
        [Parameter(Mandatory)][hashtable]$ArmHashes,
        [object[]]$Toolhelp = @(),
        [object[]]$Provenance = @(),
        [long]$MissionPid = 0,
        [bool]$FreshProfile = $false,
        [bool]$Completed = $true,
        [bool]$CaptureComplete = $true,
        [bool]$EnumerationComplete = $true,
        [string]$Session = '',
        [string]$ExpectedSession = '',
        [AllowEmptyString()][string]$ExpectedMap = '',
        [AllowEmptyString()][string]$LoadedMap = ''
    )
    function Fail([string]$code, [string]$detail) {
        return @{ ok = $false; code = $code; detail = $detail }
    }
    $expected = Get-ExpectedMissionModules $MapDll
    if ($null -eq $expected) {
        return Fail 'MAP_DLL_UNKNOWN' "map mission DLL is not a recognized VRV mission module: '$MapDll'"
    }
    if (!$Completed -or !$CaptureComplete) {
        return Fail 'CAPTURE_INCOMPLETE' 'the run or its capture did not complete; it is not accepted'
    }
    if ($Session -and $ExpectedSession -and $Session -ne $ExpectedSession) {
        return Fail 'SESSION_MISMATCH' "run session '$Session' does not match expected '$ExpectedSession'"
    }
    # P0-03 scenario identity: the mission the engine actually loaded must be
    # the requested map. T-1112 measured 'chilli.bzn' in PLAY NOW, which has no
    # such catalogue entry: the pool fell back and four 'chilli' runs loaded
    # four different maps. The loaded map name is mandatory evidence.
    if ($ExpectedMap) {
        if (!$LoadedMap) {
            return Fail 'SCENARIO_MAP_UNVERIFIED' "the loaded map name was not read for requested '$ExpectedMap'"
        }
        if ($LoadedMap -ine $ExpectedMap) {
            return Fail 'SCENARIO_MAP_MISMATCH' "requested map '$ExpectedMap' but the engine loaded '$LoadedMap'"
        }
    }
    $arm = @{}
    foreach ($k in $ArmHashes.Keys) {
        $leaf = (($k -split '[\\/]')[-1]).ToLowerInvariant()
        $arm[$leaf] = ([string]$ArmHashes[$k]).ToUpperInvariant()
    }
    $entries = [Collections.Generic.List[object]]::new()
    foreach ($t in @($Toolhelp)) {
        if ($null -eq $t) { continue }
        $leafRaw = if ($t.leaf) { $t.leaf } else { $t.name }
        if (!$leafRaw) { continue }
        $leaf = (($leafRaw -split '[\\/]')[-1]).ToLowerInvariant()
        $entries.Add(@{ leaf = $leaf; sha256 = ([string]$t.sha256).ToUpperInvariant(); source = 'toolhelp32'; pid = $t.pid; session = $t.session })
    }
    foreach ($p in @($Provenance)) {
        if ($null -eq $p) { continue }
        $leafRaw = if ($p.leaf) { $p.leaf } else { $p.name }
        if (!$leafRaw) { continue }
        $leaf = (($leafRaw -split '[\\/]')[-1]).ToLowerInvariant()
        $entries.Add(@{
                leaf    = $leaf
                sha256  = ([string]$p.sha256).ToUpperInvariant()
                source  = if ($p.source) { [string]$p.source } else { 'provenance-pid' }
                pid     = $p.pid
                session = $p.session
            })
    }
    $usable = [Collections.Generic.List[object]]::new()
    foreach ($e in $entries) {
        $isToolhelp = $e.source -eq 'toolhelp32'
        if ($isToolhelp -and !$EnumerationComplete) {
            # A partial enumeration is not negative evidence either way; the
            # Toolhelp rows cannot carry the acceptance alone, the provenance
            # line the DLL wrote itself must.
            continue
        }
        if ($e.session -and $Session -and [string]$e.session -ne $Session) {
            return Fail 'SESSION_MISMATCH' "evidence for $($e.leaf) belongs to session '$($e.session)', not '$Session'"
        }
        if (!$isToolhelp) {
            if ($null -ne $e.pid -and [long]$e.pid -ne 0) {
                if ($MissionPid -gt 0 -and [long]$e.pid -ne $MissionPid) {
                    return Fail 'PID_MISMATCH' "provenance record for $($e.leaf) belongs to pid $($e.pid), not mission pid $MissionPid"
                }
            } elseif ($e.source -eq 'provenance-fresh-profile' -and !$FreshProfile) {
                return Fail 'NOT_FRESH_PROFILE' "unbound provenance record for $($e.leaf) is accepted only in a fresh profile"
            }
        }
        $usable.Add($e)
    }
    # Every record for one module must agree: two hashes for the same leaf is
    # a conflict (provenance vs Toolhelp32, or two provenance records).
    $byLeaf = @{}
    foreach ($e in $usable) {
        if ($byLeaf.ContainsKey($e.leaf)) {
            if ($byLeaf[$e.leaf] -ne $e.sha256) {
                return Fail 'PROVENANCE_CONFLICT' "conflicting records for $($e.leaf): $($byLeaf[$e.leaf]) vs $($e.sha256)"
            }
        } else {
            $byLeaf[$e.leaf] = $e.sha256
        }
    }
    $missionLeaf = $expected.mission
    if (!$arm.ContainsKey($missionLeaf)) {
        return Fail 'ARM_HASH_MISSING' "the arm names no hash for the scenario mission DLL $missionLeaf"
    }
    foreach ($leaf in $byLeaf.Keys) {
        if ($arm.ContainsKey($leaf) -and $arm[$leaf] -ne $byLeaf[$leaf]) {
            if ($leaf -eq $missionLeaf) {
                return Fail 'WRONG_MISSION_HASH' "the scenario mission DLL $leaf is evidenced at $($byLeaf[$leaf]), not the arm hash $($arm[$leaf])"
            }
            return Fail 'STALE_ARM_HASH' "$leaf hash $($byLeaf[$leaf]) is not the expected arm hash $($arm[$leaf])"
        }
    }
    if (!$byLeaf.ContainsKey($missionLeaf)) {
        return Fail 'MISSION_DLL_MISSING' "the scenario mission DLL $missionLeaf is not evidenced; auxiliary modules alone do not satisfy mission provenance"
    }
    return @{ ok = $true; code = 'OK'; detail = "mission DLL $missionLeaf evidenced at the arm hash $($arm[$missionLeaf])" }
}

function Read-VrvProvenanceRecords {
    <#
    .SYNOPSIS
    The VRV provenance banner records of one VRV.log that belong to one game
    process, each carrying source ('provenance-pid' or 'provenance-fresh-profile'),
    pid and an optional session name.
    .DESCRIPTION
    Wave I P0-01/P0-03 (T-1114): the same pid binding as Measure-VrvMission's
    Read-ProvenanceModules, shared by the promoted benchmark lab. An unbound
    banner (older builds) is usable only in a genuinely fresh profile.
    #>
    [CmdletBinding()]
    param(
        [Parameter(Mandatory)][string]$LogPath,
        [long]$ProcessId = 0,
        [bool]$FreshProfile = $true,
        [string]$Session = ''
    )
    $out = [Collections.Generic.List[object]]::new()
    if (!(Test-Path -LiteralPath $LogPath)) { return @() }
    foreach ($line in [IO.File]::ReadAllLines($LogPath)) {
        if ($line -notmatch '^VRV provenance: .*? module=(.+?) sha256=([0-9A-Fa-f]{64})(?= )') { continue }
        $entry = @{ path = $Matches[1]; sha256 = $Matches[2].ToUpperInvariant(); leaf = (Split-Path -Leaf $Matches[1]).ToLowerInvariant() }
        if ($line -match ' pid=(\d+)\s*$') {
            if ($ProcessId -gt 0 -and [long]$Matches[1] -ne $ProcessId) { continue }
            $entry.source = 'provenance-pid'; $entry.pid = [long]$Matches[1]
        } elseif ($FreshProfile) {
            $entry.source = 'provenance-fresh-profile'
        } else {
            continue
        }
        if ($Session) { $entry.session = $Session }
        $out.Add($entry)
    }
    return $out.ToArray()
}

function Get-VrvMapIdentity {
    <#
    .SYNOPSIS
    Scenario identity of one map: the mounted geometry candidate set, its
    unique SHA-256 (when all geometry copies agree) and the mission DLL the
    BZN names.
    .DESCRIPTION
    Roots searched: the package item's own VRV/Maps/Catalogue trees, the
    workshop directories the package cfg mounts (AddDirRecurse("@workshop\...")),
    the game's bz2r_res and the profile's addon directory. Catalogue marker
    files (<128 bytes) are listed but never counted as geometry.
    #>
    [CmdletBinding()]
    param(
        [Parameter(Mandatory)][string]$Map,
        [Parameter(Mandatory)][string]$ItemDir,
        [string]$CfgPath,
        [string]$WorkshopRoot,
        [string]$GameDir,
        [string]$ProfileDir
    )
    $found = @()
    foreach ($rootName in @('VRV', 'Maps', 'Catalogue')) {
        $root = Join-Path $ItemDir $rootName
        if (Test-Path -LiteralPath $root) { $found += Get-ChildItem -LiteralPath $root -Filter $Map -File -Recurse }
    }
    if ($CfgPath -and (Test-Path -LiteralPath $CfgPath)) {
        foreach ($line in @(Get-Content -LiteralPath $CfgPath)) {
            if ($line -match 'AddDirRecurse\("@workshop\\([^"]+)"\)') {
                if ($WorkshopRoot) {
                    $root = Join-Path $WorkshopRoot $Matches[1]
                    if (Test-Path -LiteralPath $root) { $found += Get-ChildItem -LiteralPath $root -Filter $Map -File -Recurse }
                }
            }
        }
    }
    $extra = @()
    if ($GameDir) { $extra += (Join-Path $GameDir 'bz2r_res') }
    if ($ProfileDir) { $extra += (Join-Path $ProfileDir 'addon') }
    foreach ($root in $extra) {
        if ($root -and (Test-Path -LiteralPath $root)) { $found += Get-ChildItem -LiteralPath $root -Filter $Map -File -Recurse }
    }
    $candidates = @($found | Sort-Object FullName -Unique | ForEach-Object {
            $marker = $_.Length -lt 128 -and ([IO.File]::ReadAllText($_.FullName)).StartsWith('// VRV catalogue marker.')
            @{ path = $_.FullName; sha256 = (Get-FileHash -LiteralPath $_.FullName).Hash; catalogueMarker = $marker }
        })
    $geometry = @($candidates | Where-Object { !$_.catalogueMarker })
    $identity = $null
    if ($geometry.Count -gt 0 -and (@($geometry.sha256 | Sort-Object -Unique).Count -eq 1)) {
        $identity = @{ sha256 = $geometry[0].sha256; matchingPaths = @($geometry.path) }
    }
    $missionDll = $null
    if ($geometry.Count -gt 0) { $missionDll = Get-BznMissionDll $geometry[0].path }
    return @{ candidates = $candidates; geometry = $geometry; mapIdentity = $identity; mapMissionDll = $missionDll }
}

