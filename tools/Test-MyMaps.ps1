<# Map Creator's My maps (src/shared/MyMaps.h, T-837) without the game, in the
debug and the release build: the saved maps a profile's addon folder lists,
the table the menu trip opens a row from, the files it carries into the
trip's overlay and the shell list. Then the wiring: the trip opens row
kTRIP (MapPreparation.cpp OpenMyMap), the startup, every trip and the end of
every mission write the list, and the item carries its placeholder. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-my-maps-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	$vcvars = $env:VCVARS
	if (-not $vcvars) {
		$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
		$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
		$vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
	}
	$placeholder = Join-Path $repo 'mod/Data/Config/Shell/vrv_mymaps_list.cfg'
	foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
		$exe = Join-Path $work 'mymaps.exe'
		$runner = Join-Path $work 'build.cmd'
		[IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /utf-8 $flags /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/mymaps.obj`" `"$PSScriptRoot/tests/MyMapsTests.cpp`"`r`n", [Text.Encoding]::ASCII)
		& $env:ComSpec /d /c $runner
		if ($LASTEXITCODE) { throw 'My maps fixture did not compile.' }
		& $exe $placeholder
		if ($LASTEXITCODE) { throw 'My maps fixture failed.' }
	}
	$strip = { param($path) ([IO.File]::ReadAllLines((Join-Path $repo $path)) | ForEach-Object { ($_ -split '//', 2)[0] }) -join "`n" }
	$prep = & $strip 'src/shared/MapPreparation.cpp'
	if ($prep -notmatch 'else if\(mode==vrv::mymaps::kTRIP\)\s*\{[^}]*OpenMyMap\(projected,myMaps\)') { throw 'The menu trip does not open My maps rows (MapPreparation.cpp OpenMyMap).' }
	if ($prep -notmatch 'myMaps=mode==vrv::mymaps::kTRIP\?vrv::mymaps::ReadTable\(\)') { throw 'The trip must read the rows the menu showed before it lists the maps again.' }
	if (([regex]::Matches($prep, 'projected\.emplace\(vrv::mymaps::kLIST,vrv::mymaps::Publish\(\)\)')).Count -ne 2) { throw 'The startup and every trip must mount the list.' }
	if ($prep -notmatch 'IFace_SetInteger\("vrv\.maps\.edit",edit\)') { throw 'A map opened from My maps must be an editing session (vrv.maps.edit from vrv.maps.editload, T-1009).' }
	$boot = & $strip 'src/shared/WorkshopBootstrap.cpp'
	if ($boot -notmatch '(?s)void ReleaseWorkshopRuntimeData\(\).*?vrv::mymaps::Publish\(') { throw 'The end of a mission must list the maps it saved (WorkshopBootstrap.cpp ReleaseWorkshopRuntimeData).' }
	$package = [IO.File]::ReadAllText((Join-Path $PSScriptRoot 'Get-PackageData.ps1'))
	if (-not $package.Contains("'Data/Config/Shell/vrv_mymaps_list.cfg'")) { throw 'The item does not carry the My maps placeholder (Get-PackageData.ps1).' }
	$maps = [IO.File]::ReadAllText((Join-Path $repo 'mod/Data/Config/Shell/vrv_shell_maps.cfg'))
	$trip = [regex]::Match([IO.File]::ReadAllText((Join-Path $repo 'src/shared/MyMaps.h')), 'kTRIP = (\d+);').Groups[1].Value
	if ($maps -notmatch 'ExecOptional\("vrv_mymaps_list\.cfg"\);' -or $maps -notmatch ('Cmd\("vrv\.play\.trip ' + $trip + '"\);\s*Cmd\("shell\.single\.launch vrv_trip\.bzn"\);') -or
		$maps -notmatch 'OnEvent\("ShowMine"\)\s*\{[^}]*Activate\("\|VrvMyMaps"\);') { throw 'Map Creator''s My maps does not show the list or open its row (New-MainMenu.ps1).' }
	# T-1011: the list's integer variable is the selected row's 0-based index.
	if ($prep -notmatch 'RowFromSelection\(IFace_GetInteger\("vrv\.maps\.open"\)\)') { throw 'OpenMyMap must turn the list selection (0-based) into the 1-based row (MyMaps.h RowFromSelection).' }
	# SAIHANDOFF XVII: the Export portable button and its trip.
	$exportTrip = [regex]::Match([IO.File]::ReadAllText((Join-Path $repo 'src/shared/MyMaps.h')), 'kEXPORT_TRIP = (\d+);').Groups[1].Value
	if (-not $exportTrip -or $maps -notmatch 'CreateControl\("Export", "BUTTON"\)[^\r\n]*Text\("Export portable map"\)[^\r\n]*NotifyParent\("Button::Press", "Export"\)' -or
		$maps -notmatch ('OnEvent\("Export"\)\s*\{[^}]*Cmd\("vrv\.play\.trip ' + $exportTrip + '"\);[^}]*Cmd\("shell\.single\.launch vrv_trip\.bzn"\);') -or
		$maps -notmatch 'ExecOptional\("vrv_mymaps_export\.cfg"\);') { throw 'My maps has no Export portable button or its trip (New-MainMenu.ps1).' }
	$vars = [IO.File]::ReadAllText((Join-Path $repo 'mod/Data/Config/Shell/vrv_maps_vars.cfg'))
	if ($vars -notmatch 'CreateString\("vrv\.maps\.portable\.status", ""\);' -or $vars -notmatch 'CreateString\("vrv\.maps\.portable\.dep2", ""\);') { throw 'My maps does not create its portable status variables.' }
	if ($prep -notmatch 'mode==vrv::mymaps::kEXPORT_TRIP\?vrv::mymaps::ReadTable\(\)' -or $prep -notmatch 'ExportMyMap\(projected,exportMaps\)' -or
		$prep -notmatch 'vrv::portable::ShellCfgForMenu\(result\)' -or $prep -notmatch 'vrv_mymaps_export\.cfg') { throw 'The menu trip does not export the picked My maps row and publish its status.' }
	$vars = [IO.File]::ReadAllText((Join-Path $repo 'mod/Data/Config/Shell/vrv_maps_vars.cfg'))
	if ($vars -notmatch 'CreateInteger\("vrv\.maps\.open", 0\);') { throw 'vrv.maps.open is the list selection index: it must default to 0 (the first row).' }
	if ($maps -notmatch 'Cmd\("vrv\.maps\.open 0"\);') { throw 'ShowMine must pick the first row by its index (0), not 1 (New-MainMenu.ps1).' }
	# T-1012: the MPI tick builds the computers' bases; an editing session must skip it.
	$strat = & $strip 'src/strategy/VRVStrat.cpp'
	if ($strat -notmatch '(?s)void Strategy02::ExecuteMpi\(void\)\s*\{\s*if\(EditingSession\(\)\)\s*return;') { throw 'An editing session must skip the MPI tick that builds the computers (VRVStrat.cpp ExecuteMpi, T-1012).' }
	Write-Host 'PASS: My maps list, table, trip and wiring.'
} finally {
	if (Test-Path -LiteralPath $work) { Remove-Item -LiteralPath $work -Recurse -Force }
}
