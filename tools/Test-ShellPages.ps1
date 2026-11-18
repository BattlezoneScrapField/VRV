<# VRV's Options page out of the profile's addon (src/shared/ShellPages.h,
T-848). Deactivate restarts the game in its process with the stock config,
which mounts the profile's addon: a VRV page there ran VRV's files without
them and aborted the game. The page lives in VRV Shell, which only VRV's
config mounts, ahead of addon; the old copy goes once the index holds the new
one; the first-start defaults never put a game page into addon. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-shell-pages-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	$vcvars = $env:VCVARS
	if (-not $vcvars) {
		$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
		$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
		$vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
	}
	foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
		$exe = Join-Path $work 'shellpages.exe'
		$runner = Join-Path $work 'build.cmd'
		[IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/shellpages.obj`" `"$PSScriptRoot/tests/ShellPagesTests.cpp`"`r`n", [Text.Encoding]::ASCII)
		& $env:ComSpec /d /c $runner
		if ($LASTEXITCODE) { throw 'Shell pages fixture did not compile.' }
		& $exe
		if ($LASTEXITCODE) { throw 'Shell pages fixture failed.' }
	}
	$strip = { param($path) ([IO.File]::ReadAllLines((Join-Path $repo $path)) | ForEach-Object { ($_ -split '//', 2)[0] }) -join "`n" }

	# The item's config mounts VRV Shell after the map overlays, before addon.
	$cfg = & $strip 'workshop/item/Mod.native.cfg'
	$shellAt = $cfg.IndexOf('AddDirRecurse("@mydocsdir\VRV Shell")')
	$addonAt = $cfg.IndexOf('AddDirRecurse("@mydocsdir\addon")')
	if ($shellAt -lt 0) { throw 'Mod.native.cfg must mount @mydocsdir\VRV Shell (T-848).' }
	if ($shellAt -gt $addonAt) { throw 'VRV Shell must be mounted before addon: the old copy there would win.' }
	if ($shellAt -lt $cfg.IndexOf('AddStream("vrv_map_overlay")')) { throw 'The map overlay must stay ahead of VRV Shell.' }

	# The writer: VRV Shell, the marker after the page, the old copy by the rule.
	$boot = & $strip 'src/shared/WorkshopBootstrap.cpp'
	$start = $boot.IndexOf('void WriteShellOptions()')
	if ($start -lt 0) { throw 'WriteShellOptions is gone.' }
	$body = $boot.Substring($start, $boot.IndexOf("`n}", $start) - $start)
	if ($body -match 'menu\s*/\s*L"bzshell_option\.cfg"') { throw 'WriteShellOptions must not write the Options page into addon\VRV Menu.' }
	if (-not $body.Contains('pages::kFOLDER') -or -not $body.Contains('pages::kPAGE')) { throw 'WriteShellOptions must write into VRV Shell.' }
	$movedAt = $body.IndexOf('MoveFileExW(temporary.c_str(),path.c_str()')
	$readyAt = $body.IndexOf('pages::kREADY_FILE')
	if ($movedAt -lt 0 -or $readyAt -lt $movedAt) { throw 'The marker must be written after the page.' }
	if ($body -match '\)\s*==\s*text\s*\)\s*return\s*;') { throw 'An unchanged page must still reach the marker and the old copy.' }
	if (-not $body.Contains('DropOldShellOptions(')) { throw 'WriteShellOptions must offer the old copy for removal.' }
	$drop = $boot.Substring($boot.IndexOf('static void DropOldShellOptions('), 900)
	if (-not ($drop -match 'MayDropOld\([^;]*DoesFileExist\(pages::kREADY\)')) { throw 'The old copy may go only when the index holds the marker.' }

	# No other writer puts a game page into addon\VRV Menu.
	foreach ($file in Get-ChildItem -LiteralPath (Join-Path $repo 'src') -Recurse -File -Include '*.cpp', '*.h') {
		$text = & $strip $file.FullName.Substring($repo.Length + 1)
		if ($text -match '(?i)\b(menu|MenuFolder\(\))\s*/\s*L?"bzshell_') { throw "$($file.Name) writes a game shell page under addon\VRV Menu." }
	}

	# The first-start defaults: applied and imported without game pages.
	$defaults = & $strip 'src/shared/NewUserDefaults.h'
	if (-not ($defaults -match 'SafeTarget\(target\)\)[^\n]*\n\s*if\(vrv::shellpages::GamePageInAddon\(target\)\)\s*continue;')) { throw 'NewUserDefaults must skip game pages in addon.' }
	$import = [IO.File]::ReadAllText((Join-Path $repo 'tools/Import-CurrentAsDefaults.ps1'))
	if (-not $import.Contains("bzshell_[^\\]*\.cfg$') { continue }")) { throw 'Import-CurrentAsDefaults must skip game pages in addon\VRV Menu.' }
	Write-Host 'PASS: the Options page in VRV Shell, mounted only by VRV; old copy and defaults.'
} finally {
	if (Test-Path -LiteralPath $work) { Remove-Item -LiteralPath $work -Recurse -Force }
}
