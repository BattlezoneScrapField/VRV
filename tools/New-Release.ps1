<#
.SYNOPSIS
Packs a VRV release for players: dist\VRV-<version>\ and dist\VRV-<version>.zip.

.DESCRIPTION
The package holds the built DLLs (Missions\), VRV's data (mod\), the
installer with the install-time generators, install.cmd / uninstall.cmd,
the changelog, referenced documentation, and the tester notes
(docs\TESTING.md as README.md). It holds
no VSR or stock game file: the installer makes VRV's data from the player's
own installed files. Build first: build.cmd release.
#>
[CmdletBinding()]
Param(
	[ValidateSet("release", "debug")]
	[string]$Config = "release"
)

$ErrorActionPreference = "Stop"
$repo = Split-Path $PSScriptRoot -Parent
$version = (Get-Content -LiteralPath (Join-Path $repo "VERSION") -TotalCount 1).Trim()
if ($version -cnotmatch '^\d+\.\d+\.\d+[a-z]?(?:-[0-9A-Za-z.-]+)?(?:\+[0-9A-Za-z.-]+)?$') { throw "Invalid release version: $version" }
$name = "VRV-$version"
$dist = Join-Path $repo "dist"
$out = Join-Path $dist $name
$zip = Join-Path $dist "$name.zip"
$build = Join-Path $repo "build\$Config"
$dlls = @("Strategy02", "Instant", "deathmatch01", "mpinstant", "StratCTF")

foreach ($d in $dlls) {
	if (-not (Test-Path -LiteralPath (Join-Path $build "$d.dll") -PathType Leaf)) { throw "$d.dll missing in $build. Run build.cmd $Config first." }
}
$tools = @("New-AiOverrides.ps1", "New-SkirmishMaps.ps1", "Add-MpiMapFiles.ps1", "New-KeyBindings.ps1", "New-EscapeMenu.ps1", "VrvDefaults.psd1", "Start-VrvMpi.ps1")
$files = @("install.ps1", "install.cmd", "uninstall.cmd", "VERSION", "CHANGELOG.md", "CREDITS.md")
$docs = @("CHANGES.md", "BUGFIX_LIST_GBD.md", "BEHAVIOR_SPEC.md", "PROVENANCE.md", "LICENSING.md", "CONTROLS.md", "IDEAS_StockExpansion.md", "README.ru.md")
foreach ($f in $files + @("mod\VRV.cfg", "docs\TESTING.md") + @($tools | ForEach-Object { "tools\$_" }) + @($docs | ForEach-Object { "docs\$_" })) {
	if (-not (Test-Path -LiteralPath (Join-Path $repo $f) -PathType Leaf)) { throw "Release file missing: $f" }
}
$packageData = @(& (Join-Path $PSScriptRoot 'Get-PackageData.ps1') -SourceRoot $repo)

# Validate the absolute output before replacing an earlier package. Reject
# junctions anywhere in the old package so deletion stays inside dist.
function Assert-RegularTree([string]$Path) {
	$item = Get-Item -LiteralPath $Path -Force
	if ($item.Attributes -band [IO.FileAttributes]::ReparsePoint) { throw "Release output contains a link: $Path" }
	if ($item.PSIsContainer) {
		foreach ($child in Get-ChildItem -LiteralPath $Path -Force) { Assert-RegularTree $child.FullName }
	}
}
$dist = [IO.Path]::GetFullPath($dist)
$out = [IO.Path]::GetFullPath($out)
if ((Split-Path $out -Parent) -ine $dist) { throw "Release output is outside dist: $out" }
if ((Test-Path -LiteralPath $dist) -and ((Get-Item -LiteralPath $dist -Force).Attributes -band [IO.FileAttributes]::ReparsePoint)) { throw "dist must be a regular directory." }
if (Test-Path -LiteralPath $out) {
	Assert-RegularTree $out
	Remove-Item -LiteralPath $out -Recurse -Force
}
if (Test-Path -LiteralPath $zip) { Remove-Item -LiteralPath $zip -Force }
New-Item -ItemType Directory -Force (Join-Path $out "Missions"), (Join-Path $out "tools"), (Join-Path $out "docs") | Out-Null

foreach ($d in $dlls) { Copy-Item -LiteralPath (Join-Path $build "$d.dll") -Destination (Join-Path $out "Missions") }
foreach ($entry in $packageData) {
	$destination = Join-Path (Join-Path $out 'mod') $entry.Relative
	New-Item -ItemType Directory -Force -Path (Split-Path $destination -Parent) | Out-Null
	Copy-Item -LiteralPath $entry.Source -Destination $destination
}
foreach ($t in $tools) {
	Copy-Item -LiteralPath (Join-Path $repo "tools\$t") -Destination (Join-Path $out "tools")
}
foreach ($f in $files) { Copy-Item -LiteralPath (Join-Path $repo $f) -Destination $out }
foreach ($d in $docs) { Copy-Item -LiteralPath (Join-Path $repo "docs\$d") -Destination (Join-Path $out "docs") }
Copy-Item -LiteralPath (Join-Path $repo "docs\TESTING.md") -Destination (Join-Path $out "README.md")

$ascii = [System.Text.Encoding]::ASCII
# Hash every package file, including installer and data, for bug reports.
$sums = foreach ($file in Get-ChildItem -LiteralPath $out -Recurse -File | Sort-Object FullName) {
	$hash = (Get-FileHash -LiteralPath $file.FullName -Algorithm SHA256).Hash.ToLowerInvariant()
	$relative = $file.FullName.Substring($out.Length + 1).Replace('\', '/')
	"$hash  $relative"
}
[System.IO.File]::WriteAllText((Join-Path $out "SHA256SUMS.txt"), (($sums -join "`r`n") + "`r`n"), $ascii)

& (Join-Path $PSScriptRoot "Test-Publishable.ps1") -Path $out
if ($LASTEXITCODE) { throw "Release package holds unpublishable content: $out" }
Compress-Archive -LiteralPath $out -DestinationPath $zip
$zipHash = (Get-FileHash -LiteralPath $zip -Algorithm SHA256).Hash.ToLowerInvariant()
[IO.File]::WriteAllText("$zip.sha256", "$zipHash  $name.zip`r`n", $ascii)
$fileCount = @(Get-ChildItem -LiteralPath $out -Recurse -File).Count
Write-Host "Release $name : $fileCount files, $([math]::Round((Get-Item -LiteralPath $zip).Length / 1KB)) KB -> $zip"
return $zip
