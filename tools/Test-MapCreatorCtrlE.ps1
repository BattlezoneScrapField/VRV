# T-903 / SRC-784: prove the whole Map Creator -> Ctrl+E path from the bytes a
# player actually runs, without starting the game (the owner holds GUI testing).
# The path is: Map Creator arms vrv.maps.edit, Create launches the trip, the
# trip mission (VrvPrepare.dll) never consumes the request, the real map's
# mission reads it, switches bzeditor on and opens the editor by itself.
[CmdletBinding()]
param(
    [string]$Package,
    [string]$SourceDir
)
$ErrorActionPreference = 'Stop'
$toolsDir = if ($PSScriptRoot) { $PSScriptRoot } else { Split-Path -Parent $MyInvocation.MyCommand.Path }
$projectDir = Split-Path $toolsDir -Parent
if (-not $Package) { $Package = Join-Path $projectDir 'dist\workshop\VRV' }
if (-not $SourceDir) { $SourceDir = Join-Path $projectDir 'src\shared' }
$checks = 0
$errors = New-Object System.Collections.Generic.List[string]

function Check([bool]$Pass, [string]$Text) {
    $script:checks++
    if (-not $Pass) { $script:errors.Add($Text) }
}

function Read-Text([string]$Path) {
    if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) { return $null }
    return [Text.Encoding]::GetEncoding(28591).GetString([IO.File]::ReadAllBytes($Path))
}

$shell = Join-Path $Package 'VRV/Config/Shell/vrv_shell_maps.cfg'
$guard = Join-Path $Package 'VRV/Config/Shell/vrv_menu_guard.cfg'
$vars  = Join-Path $Package 'VRV/Config/Shell/vrv_maps_vars.cfg'
$trip  = Join-Path $Package 'VRV/Preparation/vrv_trip.bzn'
$strat = Join-Path $Package 'VRV/Missions/Strategy02.dll'
$inst  = Join-Path $Package 'VRV/Missions/Instant.dll'

$menu = Read-Text $shell
Check ($null -ne $menu) "the packaged Map Creator shell file is missing: $shell"
$guardText = Read-Text $guard
Check ($null -ne $guardText) "the packaged menu guard is missing: $guard"
$varsText = Read-Text $vars
Check ($null -ne $varsText) "the packaged map variables file is missing: $vars"

if ($menu -ne $null) {
    # The Start window is the Map Creator's "Start a map" page.
    $start = $menu.IndexOf('CreateControl("Start", "WINDOW")')
    $mine = $menu.IndexOf('CreateControl("Mine", "WINDOW")', [Math]::Max($start, 0))
    Check ($start -ge 0 -and $mine -gt $start) 'the Start a map page is missing from the shipped shell'
    if ($start -ge 0 -and $mine -gt $start) {
        $page = $menu.Substring($start, $mine - $start)
        Check ($page -match '(?s)OnEvent\("Open"\)\s*\{\s*Cmd\("vrv\.maps\.edit 1"\);') `
            'opening Map Creator does not arm vrv.maps.edit before the Instant list'
        Check ($page -match '(?s)OnEvent\("Create"\)\s*\{[^}]*Cmd\("shell\.single\.launch vrv_trip\.bzn"\);') `
            'Create does not pass through the trip mission that mounts the new map'
        $blank = [regex]::Match($page, '(?s)OnEvent\("Blank"\)\s*\{[^}]*\}')
        Check $blank.Success 'the Blank map callback is missing'
        if ($blank.Success) {
            $blankText = $blank.Value
            $armAt = $blankText.IndexOf('Cmd("vrv.maps.edit 1");')
            $launchAt = $blankText.IndexOf('Cmd("shell.single.launch vrv_new_blank.bzn");')
            Check ($armAt -ge 0 -and $launchAt -gt $armAt) `
                'the Blank map launch does not arm vrv.maps.edit immediately before it'
        }
        # A My Maps entry that edits an existing map arms the same intent.
        Check ($menu -match '(?s)CreateControl\("Mine", "WINDOW"\).*?OnEvent\("Instant"\)\s*\{\s*Deactivate\("\|VrvMyMaps"\);\s*Cmd\("vrv\.maps\.edit 1"\);') `
            'opening an existing map from My Maps does not arm vrv.maps.edit'
    }
    # Negative control: the same matcher must reject a page with the intent lost.
    $broken = $menu -replace 'Cmd\("vrv\.maps\.edit 1"\);', ''
    $brokenStart = $broken.IndexOf('CreateControl("Start", "WINDOW")')
    $brokenMine = $broken.IndexOf('CreateControl("Mine", "WINDOW")', [Math]::Max($brokenStart, 0))
    $brokenPage = $broken.Substring($brokenStart, $brokenMine - $brokenStart)
    Check (-not ($brokenPage -match '(?s)OnEvent\("Open"\)\s*\{\s*Cmd\("vrv\.maps\.edit 1"\);')) `
        'the path check accepts a page with the editing intent removed'
}

if ($guardText -ne $null) {
    Check ($guardText.Contains('CreateInteger("vrv.maps.edit", 0);')) `
        'the menu guard does not create vrv.maps.edit'
}
if ($varsText -ne $null) {
    Check ($varsText.Contains('CreateInteger("vrv.maps.edit", 0);')) `
        'the map variables file does not create vrv.maps.edit'
}

# The trip mission is VrvPrepare.dll: its BuildMission never reaches the map
# mission's NoteMapCreatorStart, so the request survives the trip.
$tripBytes = if (Test-Path -LiteralPath $trip -PathType Leaf) { [IO.File]::ReadAllBytes($trip) } else { $null }
Check ($null -ne $tripBytes) "the trip mission is missing: $trip"
if ($tripBytes -ne $null) {
    $tripText = [Text.Encoding]::GetEncoding(28591).GetString($tripBytes)
    Check ($tripText.Contains('VrvPrepare.dll')) 'the trip mission does not name VrvPrepare.dll'
    Check (-not $tripText.Contains('Strategy02.dll') -and -not $tripText.Contains('Instant.dll')) `
        'the trip mission names a map mission DLL and would consume the editing request'
}

# The source that consumes and acts on the request.
$bootstrap = Read-Text (Join-Path $SourceDir 'WorkshopBootstrap.cpp')
Check ($null -ne $bootstrap) 'WorkshopBootstrap.cpp is missing'
if ($bootstrap -ne $null) {
    Check ($bootstrap.Contains('IFace_GetInteger("vrv.maps.edit")==1')) `
        'NoteMapCreatorStart does not read vrv.maps.edit'
    Check ($bootstrap -match 'PrepareWorkshopRuntimeData\(\)[\s\S]*?NoteMapCreatorStart\(\);') `
        'NoteMapCreatorStart is not called from PrepareWorkshopRuntimeData'
}
$orders = Read-Text (Join-Path $SourceDir 'UnitOrders.cpp')
Check ($null -ne $orders) 'UnitOrders.cpp is missing'
if ($orders -ne $null) {
    Check ($orders.Contains('const bool mapCreator = TakeMapCreatorCheats();')) `
        'the mission does not take the Map Creator cheat request'
    Check ($orders -match 'if\(mapCreator\)[\s\S]*?vrv::cheats::Set\(kTEST_CHEATS, 5, true, read, send\);') `
        'a Map Creator launch does not switch the test cheats on'
    Check ($orders.Contains('m_EditorAutoOpen = 1;')) `
        'a Map Creator launch does not ask the editor to open by itself'
    Check ($orders.Contains('"game.cheat bzeditor"')) `
        'the test cheat list does not include bzeditor'
}
$prep = Read-Text (Join-Path $SourceDir 'MapPreparation.cpp')
Check ($null -ne $prep) 'MapPreparation.cpp is missing'
if ($prep -ne $null) {
    Check ($prep -match '_stricmp\(mission,"vrv_trip\.bzn"\)\)\s*\{trip=true;Trip\(\);return;\}') `
        'the trip mission no longer returns before the map runtime preparation'
}

# The built mission DLL carries the Map Creator branch the owner will run.
function Has-Bytes([string]$Path, [string]$Needle) {
    if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) { return $false }
    $bytes = [IO.File]::ReadAllBytes($Path)
    return ([Text.Encoding]::GetEncoding(28591).GetString($bytes)).Contains($Needle)
}
Check (Has-Bytes $strat 'on for a map opened from Map Creator') `
    'Strategy02.dll does not carry the Map Creator cheat branch'
Check (Has-Bytes $strat 'the editor opens by itself') `
    'Strategy02.dll does not carry the Map Creator auto-open branch'
Check (Has-Bytes $inst 'on for a map opened from Map Creator') `
    'Instant.dll does not carry the Map Creator cheat branch'
Check (Has-Bytes $inst 'the editor opens by itself') `
    'Instant.dll does not carry the Map Creator auto-open branch'

if ($errors.Count -ne 0) {
    foreach ($error in $errors) { Write-Host ("FAIL: " + $error) }
    Write-Host ("FAIL: Map Creator Ctrl+E path, {0} failure(s) in {1} checks." -f $errors.Count, $checks)
    exit 1
}
Write-Host ("PASS: {0} Map Creator Ctrl+E path checks (menu intent, trip survival, mission cheats, DLL branches)." -f $checks)
exit 0
