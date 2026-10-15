<#
.SYNOPSIS
Packs a VRV release for players: dist\VRV-<version>\ and dist\VRV-<version>.zip.

.DESCRIPTION
The package holds the built DLLs (Missions\), VRV's data (mod\), the
installer with the install-time generators, install.cmd / uninstall.cmd,
the changelog and the tester notes (docs\TESTING.md as README.md). It holds
no VSR or stock game file: the installer makes VRV's data from the player's
own installed files. Build first: build.cmd release.
#>
[CmdletBinding()]
Param(
	[string]$Config = "release"
)

$ErrorActionPreference = "Stop"
$repo = Split-Path $PSScriptRoot -Parent
$version = (Get-Content (Join-Path $repo "VERSION") -TotalCount 1).Trim()
$name = "VRV-$version"
$dist = Join-Path $repo "dist"
$out = Join-Path $dist $name
$zip = Join-Path $dist "$name.zip"
$build = Join-Path $repo "build\$Config"
$dlls = @("Strategy02", "Instant", "deathmatch01", "mpinstant", "StratCTF")

foreach ($d in $dlls) {
	if (-not (Test-Path (Join-Path $build "$d.dll"))) { throw "$d.dll missing in $build. Run build.cmd $Config first." }
}
if (Test-Path $out) { Remove-Item -Recurse -Force $out }
if (Test-Path $zip) { Remove-Item -Force $zip }
New-Item -ItemType Directory -Force (Join-Path $out "Missions"), (Join-Path $out "tools") | Out-Null

foreach ($d in $dlls) { Copy-Item (Join-Path $build "$d.dll") (Join-Path $out "Missions") }
Copy-Item -Recurse (Join-Path $repo "mod") $out
foreach ($t in @("New-AiOverrides.ps1", "New-SkirmishMaps.ps1", "New-KeyBindings.ps1")) {
	Copy-Item (Join-Path $repo "tools\$t") (Join-Path $out "tools")
}
foreach ($f in @("install.ps1", "VERSION", "CHANGELOG.md")) { Copy-Item (Join-Path $repo $f) $out }
Copy-Item (Join-Path $repo "docs\TESTING.md") (Join-Path $out "README.md")

$ascii = [System.Text.Encoding]::ASCII
[System.IO.File]::WriteAllText((Join-Path $out "install.cmd"), (@(
	"@echo off",
	"rem Installs VRV $version into Battlezone Combat Commander (found through Steam).",
	"rem Close the game first. Arguments go to install.ps1, e.g. -BzDir ""D:\SteamLibrary\steamapps\common\BZ2R"".",
	"powershell -NoProfile -ExecutionPolicy Bypass -File ""%~dp0install.ps1"" %*",
	"pause"
) -join "`r`n") + "`r`n", $ascii)
[System.IO.File]::WriteAllText((Join-Path $out "uninstall.cmd"), (@(
	"@echo off",
	"rem Removes VRV from Battlezone Combat Commander. Close the game first.",
	"powershell -NoProfile -ExecutionPolicy Bypass -File ""%~dp0install.ps1"" -Uninstall %*",
	"pause"
) -join "`r`n") + "`r`n", $ascii)

# Checksums of the DLLs, for bug reports.
$sha = [System.Security.Cryptography.SHA256]::Create()
$sums = foreach ($d in $dlls) {
	$bytes = [System.IO.File]::ReadAllBytes((Join-Path $out "Missions\$d.dll"))
	$hash = [BitConverter]::ToString($sha.ComputeHash($bytes)).Replace("-", "").ToLowerInvariant()
	"$hash  Missions/$d.dll"
}
$sha.Dispose()
[System.IO.File]::WriteAllText((Join-Path $out "SHA256SUMS.txt"), (($sums -join "`r`n") + "`r`n"), $ascii)

Compress-Archive -Path $out -DestinationPath $zip
$files = @(Get-ChildItem -Recurse -File $out).Count
Write-Host "Release $name : $files files, $([math]::Round((Get-Item $zip).Length / 1KB)) KB -> $zip"
return $zip
