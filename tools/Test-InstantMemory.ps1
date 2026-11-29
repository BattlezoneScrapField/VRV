<# Instant Action memory (src/shared/InstantMemory.h, T-836) without the game,
in the debug and the release build: the file a launched game writes, what the
menu reads back, what a game without that map keeps, the placeholder. Then the
wiring: both Launch buttons mark the launch, the screen runs the file after
its own start, the guard creates the mark, the game that starts writes the
file before it clears PLAY NOW's mark, the startup and every trip mount it
and the item carries the placeholder. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-instant-memory-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	$vcvars = $env:VCVARS
	if (-not $vcvars) {
		$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
		$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
		$vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
	}
	$placeholder = Join-Path $repo 'mod/Data/Config/Shell/vrv_instant_values.cfg'
	foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
		$exe = Join-Path $work 'instantmemory.exe'
		$runner = Join-Path $work 'build.cmd'
		[IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /utf-8 $flags /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/instantmemory.obj`" `"$PSScriptRoot/tests/InstantMemoryTests.cpp`"`r`n", [Text.Encoding]::ASCII)
		& $env:ComSpec /d /c $runner
		if ($LASTEXITCODE) { throw 'Instant Action memory fixture did not compile.' }
		& $exe $placeholder
		if ($LASTEXITCODE) { throw 'Instant Action memory fixture failed.' }
	}
	$strip = { param($path) ([IO.File]::ReadAllLines((Join-Path $repo $path)) | ForEach-Object { ($_ -split '//', 2)[0] }) -join "`n" }

	# The screen: both Launch buttons (the screen and page 2) and the map list's
	# double click mark the launch; the file runs after the screen's own start.
	$shell = Join-Path $repo 'mod/Data/Config/Shell'
	$main = [IO.File]::ReadAllText((Join-Path $shell 'bzshell_instant.cfg'))
	if (([regex]::Matches($main, 'Cmd\("vrv\.ia\.pending 1"\);\s*Cmd\("shell\.instant\.goaltype 1"\);\s*Cmd\("shell\.instant\.launch"\);')).Count -ne 2) {
		throw 'The Instant Action screen''s Launch button and map double click must mark the launch (New-InstantPages.ps1).'
	}
	if ($main -notmatch 'CreateInteger\("vrv\.ia\.pending", 0\);') { throw 'The Instant Action screen does not create vrv.ia.pending.' }
	if ($main -notmatch 'OnEvent\("Control::StartFadeInSelf"\)\s*\{[^}]*?Cmd\("shell\.instant\.load"\);\s*cmd\("shell\.instant\.loadData"\);[^}]*?Exec\("vrv_instant_values\.cfg"\);\s*\}') {
		throw 'The screen must run vrv_instant_values.cfg last in its start (after load, loadData and the defaults).'
	}
	$pages = @(Get-ChildItem -LiteralPath $shell -Filter 'bzshell_instant_xo_VRV*.cfg')
	if ($pages.Count -lt 2) { throw 'No Instant Action page 2 files found.' }
	foreach ($page in $pages) {
		$text = [IO.File]::ReadAllText($page.FullName)
		if ($text -notmatch 'OnEvent\("Launch"\)\s*\{[^}]*Cmd\("vrv\.ia\.pending 1"\);\s*Cmd\("shell\.instant\.goaltype 1"\);\s*Cmd\("shell\.instant\.launch"\);') {
			throw "$($page.Name): page 2's Launch does not mark the launch."
		}
		if ($text.Contains('vrv_instant_values.cfg')) { throw "$($page.Name): page 2 must not run the memory: going back to the screen would undo its own changes." }
	}
	$guard = [IO.File]::ReadAllText((Join-Path $shell 'vrv_menu_guard.cfg'))
	if ($guard -notmatch 'CreateInteger\("vrv\.ia\.pending", 0\);') { throw 'vrv_menu_guard.cfg must create vrv.ia.pending before a mission reads it (New-MainMenu.ps1).' }

	# The game: the file is written before PLAY NOW's mark is cleared, and the
	# session's copy is refreshed in the same mission.
	$boot = & $strip 'src/shared/WorkshopBootstrap.cpp'
	$write = [regex]::Match($boot, '(?s)std::string RememberInstantAction\(\)\s*\{(.*?)\n\}')
	if (-not $write.Success) { throw 'WorkshopBootstrap.cpp has no RememberInstantAction.' }
	if ($write.Groups[1].Value -notmatch '(?s)IFace_GetInteger\(kPENDING\)!=1.*IFace_SetInteger\(kPENDING,0\).*vrv\.play\.pending.*IsNetworkOn\(\).*ReplaceFile\(vrv::playnow::MenuFolder\(\)/kFILE') {
		throw 'RememberInstantAction must take the mark once and skip PLAY NOW and network games before it writes the menu folder.'
	}
	# T-857: in the mission the screen's own variables read "" and 0; the map,
	# difficulty and forces are the engine's copy of the launch.
	$body = $write.Groups[1].Value
	foreach ($need in @('launched\.map=vrv::instantlaunch::LaunchedName\(\);', 'launched\.difficulty=GetInstantDifficulty\(\);',
			'launched\.computerForce=GetInstantCompForce\(\);', 'launched\.playerForce=GetInstantMyForce\(\);', 'Capture\((?s:.*?)\},launched\);')) {
		if ($body -notmatch $need) { throw "RememberInstantAction must take the engine's launch ($need), not the screen's variables." }
	}
	if ($body -match 'shell\.instant\.') { throw 'RememberInstantAction must not read the screen''s variables: the mission sees them empty.' }
	if ($boot -notmatch '#include "InstantLaunch\.h"') { throw 'WorkshopBootstrap.cpp does not include InstantLaunch.h.' }
	if ($boot -notmatch '(?s)RememberInstantAction\(\);.*?NoteStartedGame\(\);.*?current\.emplace\(vrv::instantmemory::kFILE,instant\).*?RefreshSessions\(current\)') {
		throw 'WritePlayNow must remember Instant Action before NoteStartedGame clears vrv.play.pending, and refresh the mounted copy.'
	}
	if ($boot -notmatch 'L"vrv_instant_values\.cfg"') { throw 'The stray-file cleanup must know vrv_instant_values.cfg as VRV''s own.' }
	$prep = & $strip 'src/shared/MapPreparation.cpp'
	if (([regex]::Matches($prep, 'projected\.emplace\(vrv::instantmemory::kFILE,InstantValues\(\)\)')).Count -ne 2) { throw 'The startup and every trip must mount the remembered screen.' }
	if ($prep -notmatch 'Sanitized\(text,\[\]\(const std::string& map\)\{return DoesFileExist\(map\.c_str\(\)\);\}\)') { throw 'The mounted copy must drop a map this game cannot find.' }

	# The item and the new player's defaults.
	$package = [IO.File]::ReadAllText((Join-Path $PSScriptRoot 'Get-PackageData.ps1'))
	if (-not $package.Contains("'Data/Config/Shell/vrv_instant_values.cfg'")) { throw 'The item does not carry the Instant Action placeholder (Get-PackageData.ps1).' }
	$import = [IO.File]::ReadAllText((Join-Path $PSScriptRoot 'Import-CurrentAsDefaults.ps1'))
	if ($import -notmatch 'VRV Menu' -or $import -match 'vrv_instant_values\.cfg[^\r\n]*-notin|Exclude[^\r\n]*vrv_instant_values') {
		throw 'Import-CurrentAsDefaults.ps1 must take the whole VRV Menu folder, with the Instant Action memory.'
	}
	Write-Host 'PASS: Instant Action memory file, sanitising, placeholder and wiring.'
} finally {
	if (Test-Path -LiteralPath $work) { Remove-Item -LiteralPath $work -Recurse -Force }
}
