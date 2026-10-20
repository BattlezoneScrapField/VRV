<#
.SYNOPSIS
Tests the actual release ZIP: checksums, x86 DLLs, Steam detection, install,
reinstall, dependency failures, launchers and uninstall. Uses fixture game
and Workshop folders only; never installs into the real game.
#>
[CmdletBinding()]
Param([string]$Package)

$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$version = (Get-Content -LiteralPath (Join-Path $repo 'VERSION') -TotalCount 1).Trim()
if (-not $Package) { $Package = Join-Path $repo "dist\VRV-$version.zip" }
$Package = (Resolve-Path -LiteralPath $Package).Path
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot "VRV-release-$([guid]::NewGuid().ToString('N'))"
$script:checks = 0
$assetIds = @('3532748119', '1329659846', '2785557433', '2785542655', '2814914461', '2049956570', '3493379153', '2467249743')
$dlls = @('Strategy02', 'Instant', 'deathmatch01', 'mpinstant', 'StratCTF')

function Assert([bool]$Condition, [string]$Message) {
	$script:checks++
	if (-not $Condition) { throw $Message }
}

function Write-Fixture([string]$Path, [string]$Text) {
	New-Item -ItemType Directory -Path (Split-Path $Path -Parent) -Force | Out-Null
	[IO.File]::WriteAllText($Path, $Text, [Text.Encoding]::ASCII)
}

# Keep cleanup inside this test's absolute temp directory, without following
# even a broken Workshop junction left by a failed assertion.
function Remove-Fixture([string]$Path) {
	$full = [IO.Path]::GetFullPath($Path).TrimEnd('\')
	if ((Split-Path $work -Parent) -ine $tempRoot) { throw "Unexpected fixture root: $work" }
	if (($full -ine $work) -and -not $full.StartsWith($work + '\', [StringComparison]::OrdinalIgnoreCase)) { throw "Cleanup outside fixture: $full" }
	$item = Get-Item -LiteralPath $full -Force -ErrorAction SilentlyContinue
	if (-not $item) { return }
	if ($item.PSIsContainer) {
		if (-not ($item.Attributes -band [IO.FileAttributes]::ReparsePoint)) {
			foreach ($child in Get-ChildItem -LiteralPath $full -Force) { Remove-Fixture $child.FullName }
		}
		[IO.Directory]::Delete($full)
	} else { Remove-Item -LiteralPath $full -Force }
}

# These functions are visible to install.ps1 in its child scope. No process
# is stopped and no Steam registry key is written.
$global:VrvReleaseTestProcessPath = $null
function Get-Process {
	[CmdletBinding()]
	Param([string]$Name)
	if ($null -ne $global:VrvReleaseTestProcessPath) { [pscustomobject]@{ Path = $global:VrvReleaseTestProcessPath } }
}
$global:VrvReleaseTestSteamPath = $null
function Get-ItemProperty {
	[CmdletBinding()]
	Param([string]$Path)
	if ($global:VrvReleaseTestSteamPath) { [pscustomobject]@{ SteamPath = $global:VrvReleaseTestSteamPath } }
}

function Expect-Failure([scriptblock]$Action, [string]$Message) {
	$failure = $null
	try { & $Action 6>&1 | Out-Null } catch { $failure = $_.Exception.Message }
	Assert ($null -ne $failure -and $failure.Contains($Message)) "Expected failure containing '$Message'; got '$failure'."
}

function Run-Launcher([string]$Name, [string]$GameDir) {
	$start = New-Object Diagnostics.ProcessStartInfo
	$start.FileName = Join-Path $env:SystemRoot 'System32\cmd.exe'
	$start.Arguments = '/d /s /c ""{0}" -BzDir "{1}""' -f (Join-Path $payload $Name), $GameDir
	$start.WorkingDirectory = $work
	$start.UseShellExecute = $false
	$start.CreateNoWindow = $true
	$start.RedirectStandardInput = $true
	$start.RedirectStandardOutput = $true
	$start.RedirectStandardError = $true
	$process = New-Object Diagnostics.Process
	$process.StartInfo = $start
	try {
		$null = $process.Start()
		$process.StandardInput.Close()
		$output = $process.StandardOutput.ReadToEndAsync()
		$errors = $process.StandardError.ReadToEndAsync()
		if (-not $process.WaitForExit(60000)) { $process.Kill(); throw "$Name timed out." }
		$script:launcherOutput = $output.Result + $errors.Result
		return $process.ExitCode
	} finally { $process.Dispose() }
}

try {
	# Spaces, brackets, an ampersand and a Cyrillic character exercise literal
	# paths and command-line quoting on a tester's machine.
	$unpack = Join-Path $work ("Package [VRV] & " + [char]0x0442)
	Expand-Archive -LiteralPath $Package -DestinationPath $unpack
	$payload = Join-Path $unpack "VRV-$version"
	$installer = Join-Path $payload 'install.ps1'
	Assert (Test-Path -LiteralPath $installer) 'ZIP must contain its installer under VRV-<version>.'
	Assert ((Get-Content -LiteralPath (Join-Path $payload 'VERSION') -Raw).Trim() -eq $version) 'Packaged VERSION differs.'
	Assert ((Get-Content -LiteralPath (Join-Path $payload 'README.md') -Raw).Contains("VRV $version")) 'Tester README has a stale version.'
	$archiveSum = (Get-Content -LiteralPath "$Package.sha256" -Raw).Trim()
	Assert ($archiveSum -match '^([a-f0-9]{64})  (.+)$') 'Invalid archive checksum.'
	Assert ((Get-FileHash -LiteralPath $Package).Hash -ieq $Matches[1]) 'ZIP checksum mismatch.'
	Assert ($Matches[2] -eq [IO.Path]::GetFileName($Package)) 'ZIP checksum names another archive.'
	$hashLines = @(Get-Content -LiteralPath (Join-Path $payload 'SHA256SUMS.txt'))
	$hashedFiles = @{}
	foreach ($line in $hashLines) {
		Assert ($line -match '^([a-f0-9]{64})  (.+)$') 'Invalid checksum line.'
		$hash = $Matches[1]
		$relative = $Matches[2]
		Assert (-not $hashedFiles.ContainsKey($relative)) "Duplicate checksum path: $relative"
		$hashedFiles[$relative] = $true
		$path = [IO.Path]::GetFullPath((Join-Path $payload $relative))
		Assert ($path.StartsWith($payload + '\', [StringComparison]::OrdinalIgnoreCase)) 'Checksum path escapes the package.'
		Assert ((Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash -ieq $hash) "Checksum mismatch: $relative"
	}
	Assert ($hashLines.Count -eq @(Get-ChildItem -LiteralPath $payload -Recurse -File).Count - 1) 'Every payload file needs a checksum.'
	foreach ($document in Get-ChildItem -LiteralPath $payload -Recurse -File -Filter '*.md') {
		foreach ($link in [regex]::Matches([IO.File]::ReadAllText($document.FullName), '\]\((?!https?://)([^)#]+)(?:#[^)]*)?\)')) {
			Assert (Test-Path -LiteralPath (Join-Path $document.DirectoryName $link.Groups[1].Value) -PathType Leaf) "Broken link in $($document.Name): $($link.Groups[1].Value)"
		}
	}
	Assert (@(Get-ChildItem -LiteralPath $payload -Recurse -File | Where-Object { $_.Extension -in @('.pdb', '.lib', '.obj', '.exe') -or $_.Name -eq 'LuaMission.dll' }).Count -eq 0) 'Package contains developer or stock binaries.'
	$expectedData = @(& (Join-Path $PSScriptRoot 'Get-PackageData.ps1') | ForEach-Object { $_.Relative } | Sort-Object)
	$modRoot = Join-Path $payload 'mod'
	$actualData = @(Get-ChildItem -LiteralPath $modRoot -Recurse -File | ForEach-Object { $_.FullName.Substring($modRoot.Length + 1).Replace('\', '/') } | Sort-Object)
	Assert (@(Compare-Object $expectedData $actualData).Count -eq 0) 'Package data differs from the reviewed inventory (missing data or local imports).'
	Assert (@(Get-ChildItem -LiteralPath (Join-Path $payload 'Missions') -File).Count -eq 5) 'Expected exactly five mission DLLs.'
	$configText = Get-Content -LiteralPath (Join-Path $payload 'mod\VRV.cfg') -Raw
	foreach ($id in @('VSR') + $assetIds) { Assert ($configText.Contains("\deps\$id")) "Config omits dependency: $id" }
	foreach ($dll in $dlls) {
		$bytes = [IO.File]::ReadAllBytes((Join-Path $payload "Missions\$dll.dll"))
		Assert ($bytes.Length -gt 64 -and [BitConverter]::ToUInt16($bytes, 0) -eq 0x5A4D) "$dll has no DOS header."
		$pe = [BitConverter]::ToInt32($bytes, 0x3C)
		Assert ([BitConverter]::ToUInt32($bytes, $pe) -eq 0x4550 -and [BitConverter]::ToUInt16($bytes, $pe + 4) -eq 0x14C) "$dll must be an x86 PE DLL."
	}
	foreach ($file in Get-ChildItem -LiteralPath $payload -Recurse -Filter '*.ps1' -File) {
		$tokens = $null; $parseErrors = $null
		$null = [Management.Automation.Language.Parser]::ParseFile($file.FullName, [ref]$tokens, [ref]$parseErrors)
		Assert ($parseErrors.Count -eq 0) "PowerShell parse failure: $($file.Name)"
	}

	$library = Join-Path $work 'Library [VRV] & test'
	$game = Join-Path $library 'steamapps\common\BZ2R'
	$workshop = Join-Path $library 'steamapps\workshop\content\624970'
	$vsr = Join-Path $workshop '1325933293\VSR'
	$global:VrvReleaseTestSteamPath = Join-Path $work 'Steam client'
	Write-Fixture (Join-Path $global:VrvReleaseTestSteamPath 'steamapps\libraryfolders.vdf') ('"libraryfolders" { "1" { "path" "' + $library.Replace('\', '\\') + '" } }')
	Write-Fixture (Join-Path $library 'steamapps\appmanifest_624970.acf') '"AppState" { "installdir" "BZ2R" }'
	Write-Fixture (Join-Path $game 'battlezone2.exe') 'fixture game executable'
	Write-Fixture (Join-Path $game 'Missions\LuaMission.dll') 'fixture stock LuaMission'
	Write-Fixture (Join-Path $game 'bz2r_res\bzgame_keys.cfg') 'Bind("+ctrl E", "mission.edit");'
	Write-Fixture (Join-Path $game 'bz2r_res\bzgame_command.cfg') "CreateControl(`"CommandPanel`", `"STATIC`")`r`n{`r`n`tCreateControl(`"Command7`", `"CommandPanelButton`")`r`n`t{`r`n`t}`r`n`tOnEvent(`"PressCommand0`")`r`n`t{`r`n`t`tCmd(`"control.command.item0.trigger`");`r`n`t}`r`n}`r`n"
	# An escape screen without the game's events: the installer leaves it alone
	# (Test-EscapeMenu.ps1 covers the real layout).
	Write-Fixture (Join-Path $game 'bz2r_res\bzescape.cfg') "CreateControl(`"Escape`", `"WINDOW`")`r`n{`r`n}`r`n"
	Write-Fixture (Join-Path $vsr 'ivscout.odf') "[GameObjectClass]`r`nclassLabel = `"wingman`"`r`naiName = `"ScoutFriend`"`r`n[CraftClass]`r`n"
	Write-Fixture (Join-Path $vsr 'ivserv.odf') "[GameObjectClass]`r`nclassLabel = `"service`"`r`n[CraftClass]`r`n"
	Write-Fixture (Join-Path $vsr 'test.bzn') "binarySave [1] = false`r`ndllName = strategy02.dll`r`npathName = Player_1`r`npathName = Enemy_2`r`n"
	Write-Fixture (Join-Path $vsr 'test.inf') "[DESCRIPTION]`r`nmissionName = `"Test map`"`r`n[NetVars]`r`nivar3 = 0`r`n"
	foreach ($id in $assetIds) { Write-Fixture (Join-Path $workshop "$id\sentinel.txt") $id }
	$protectedFiles = @(Get-ChildItem -LiteralPath $library -Recurse -File | ForEach-Object { [pscustomobject]@{ Path = $_.FullName; Hash = (Get-FileHash -LiteralPath $_.FullName).Hash } })
	$target = Join-Path $game 'VRV'
	$core = Join-Path $target 'Core'
	$appid = Join-Path $game 'steam_appid.txt'

	# No -BzDir: read the fixture registry value and a second Steam library.
	& $installer 6>&1 | Out-Null
	Assert (Test-Path -LiteralPath (Join-Path $target 'VERSION')) 'Steam detection or install failed.'
	foreach ($dll in $dlls) {
		Assert ((Get-FileHash -LiteralPath (Join-Path $core "Missions\$dll.dll")).Hash -eq (Get-FileHash -LiteralPath (Join-Path $payload "Missions\$dll.dll")).Hash) "$dll was not installed from the package."
	}
	Assert (Test-Path -LiteralPath (Join-Path $core 'Missions\LuaMission.dll')) 'Stock LuaMission was not copied.'
	Assert (Test-Path -LiteralPath (Join-Path $core 'AI\ivcmdr.odf')) 'AI overrides were not generated.'
	Assert (Test-Path -LiteralPath (Join-Path $core 'Config\Game\bzgame_keys.cfg')) 'Key bindings were not generated.'
	Assert (Test-Path -LiteralPath (Join-Path $core 'Missions\Instant\VRV Skirmish\test\test_vrv.inf')) 'Skirmish map was not generated.'
	foreach ($id in @('VSR') + $assetIds) {
		Assert ([bool]((Get-Item -LiteralPath (Join-Path $target "deps\$id") -Force).Attributes -band [IO.FileAttributes]::ReparsePoint)) "Missing Workshop junction: $id"
	}
	Assert ((Get-Content -LiteralPath $appid -Raw) -eq '624970') 'Steam appid was not created.'

	$oldInstall = Join-Path $core 'keep-until-valid.txt'
	Write-Fixture $oldInstall 'existing VRV'
	foreach ($relative in @('Missions\Instant.dll', 'tools\New-AiOverrides.ps1', 'tools\VrvDefaults.psd1', 'tools\Start-VrvMpi.ps1', 'mod\VRV.cfg')) {
		$file = Join-Path $payload $relative
		[IO.File]::Move($file, "$file.unavailable")
		try {
			Expect-Failure { & $installer -BzDir $game } ([IO.Path]::GetFileName($file))
			Assert (Test-Path -LiteralPath $oldInstall) "Incomplete package ($relative) damaged the existing install."
		} finally { [IO.File]::Move("$file.unavailable", $file) }
	}
	foreach ($id in @('1325933293') + $assetIds) {
		$source = Join-Path $workshop $id
		$parked = "$source.unavailable"
		[IO.Directory]::Move($source, $parked)
		try {
			Expect-Failure { & $installer -BzDir $game } $id
			Assert (Test-Path -LiteralPath $oldInstall) "Missing dependency $id damaged the existing install."
		} finally { [IO.Directory]::Move($parked, $source) }
	}
	$lua = Join-Path $game 'Missions\LuaMission.dll'
	[IO.File]::Move($lua, "$lua.unavailable")
	try {
		Expect-Failure { & $installer -BzDir $game } 'LuaMission.dll is missing'
		Assert (Test-Path -LiteralPath $oldInstall) 'Missing stock LuaMission damaged the existing install.'
	} finally { [IO.File]::Move("$lua.unavailable", $lua) }
	$global:VrvReleaseTestProcessPath = Join-Path $game 'battlezone2.exe'
	Expect-Failure { & $installer -BzDir $game } 'is running'
	Assert (Test-Path -LiteralPath $oldInstall) 'A running game damaged the existing install.'
	$global:VrvReleaseTestProcessPath = ''
	Expect-Failure { & $installer -BzDir $game -Uninstall } 'is running'
	$global:VrvReleaseTestProcessPath = Join-Path $work 'other game\battlezone2.exe'
	& $installer -BzDir $game 6>&1 | Out-Null
	$global:VrvReleaseTestProcessPath = $null
	Assert (-not (Test-Path -LiteralPath $oldInstall)) 'Reinstall left stale VRV data.'

	# Broken Workshop links and additional nested links must be detached only.
	$external = Join-Path $work 'external data'
	Write-Fixture (Join-Path $external 'keep.txt') 'keep external files'
	New-Item -ItemType Junction -Path (Join-Path $core 'external') -Value $external | Out-Null
	$source = Join-Path $workshop $assetIds[0]
	[IO.Directory]::Move($source, "$source.unavailable")
	try { & $installer -BzDir $game -Uninstall 6>&1 | Out-Null }
	finally { [IO.Directory]::Move("$source.unavailable", $source) }
	Assert (-not (Test-Path -LiteralPath $target)) 'Uninstall left the VRV folder.'
	Assert (-not (Test-Path -LiteralPath $appid)) 'Uninstall left its steam_appid.txt.'
	Assert (Test-Path -LiteralPath (Join-Path $external 'keep.txt')) 'Uninstall followed a nested junction.'
	foreach ($name in @('VRV.cfg', 'VRV.bat', 'VRV.steam_appid.created')) { Assert (-not (Test-Path -LiteralPath (Join-Path $game $name))) "Uninstall left $name." }
	& $installer -BzDir $game -Uninstall 6>&1 | Out-Null

	Write-Fixture $appid 'preexisting appid'
	& $installer -BzDir $game -KeepVsrLuaMission 6>&1 | Out-Null
	Assert (-not (Test-Path -LiteralPath (Join-Path $core 'Missions\LuaMission.dll'))) '-KeepVsrLuaMission copied stock LuaMission.'
	& $installer -BzDir $game -Uninstall 6>&1 | Out-Null
	Assert ((Get-Content -LiteralPath $appid -Raw) -eq 'preexisting appid') 'Uninstall changed a preexisting steam_appid.txt.'
	Remove-Item -LiteralPath $appid
	& $installer -BzDir $game 6>&1 | Out-Null
	Write-Fixture $appid 'appid changed after install'
	& $installer -BzDir $game -Uninstall 6>&1 | Out-Null
	Assert ((Get-Content -LiteralPath $appid -Raw) -eq 'appid changed after install') 'Uninstall removed an appid modified after install.'

	Assert ((Run-Launcher 'install.cmd' $game) -eq 0) "install.cmd failed: $script:launcherOutput"
	Assert ((Run-Launcher 'uninstall.cmd' $game) -eq 0) "uninstall.cmd failed: $script:launcherOutput"
	Assert ((Run-Launcher 'install.cmd' (Join-Path $work 'missing game')) -ne 0) 'install.cmd lost the failure exit code.'
	Assert ((Run-Launcher 'uninstall.cmd' (Join-Path $work 'missing game')) -ne 0) 'uninstall.cmd lost the failure exit code.'
	foreach ($file in $protectedFiles) { Assert ((Get-FileHash -LiteralPath $file.Path).Hash -eq $file.Hash) "Game/Workshop file changed: $($file.Path)" }
	Write-Host "PASS: $script:checks checks; release ZIP, Steam detection, nine dependencies, install/reinstall/uninstall, junction safety and CMD exit codes."
} finally {
	Remove-Fixture $work
	Remove-Variable VrvReleaseTestSteamPath, VrvReleaseTestProcessPath -Scope Global -ErrorAction SilentlyContinue
}
