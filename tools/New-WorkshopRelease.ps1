<#
.SYNOPSIS
Packages the setup-free Workshop update and its publisher handoff.
.DESCRIPTION
Run build.cmd native first. Source roots are the installed VSR directory,
its asset packs in Mod.ini order, and the game's bz2r_res directory.
The upload folder is always dist/workshop/VRV and the archive dist/VRV.zip.
Build in staging first; preserve previous outputs in dist/archive only after
the replacement is complete. The ZIP contains one VRV directory.
#>
[CmdletBinding()]
param([Parameter(Mandatory)][string[]]$Source,
    [ValidatePattern('^(?:[A-Za-z0-9][A-Za-z0-9._-]{0,19})?$')][string]$TestTag)
$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'WorkshopOutputRetention.ps1')
$repo = Split-Path $PSScriptRoot -Parent
$version = (Get-Content -LiteralPath (Join-Path $repo 'VERSION') -TotalCount 1).Trim()
if ($version -cnotmatch '^\d+\.\d+\.\d+[a-z]?$') { throw 'Invalid Workshop release VERSION.' }
$name = 'VRV'
$dist = [IO.Path]::GetFullPath((Join-Path $repo 'dist'))
New-Item -ItemType Directory -Path $dist -Force | Out-Null
function Assert-RegularOutput([string]$Path) {
    $full = [IO.Path]::GetFullPath($Path).TrimEnd('\')
    if (-not $full.StartsWith($dist + '\', [StringComparison]::OrdinalIgnoreCase)) {
        throw "Publisher output escaped dist: $full"
    }
    for ($parent = $full; $parent.Length -ge $dist.Length; $parent = Split-Path $parent -Parent) {
        if ((Test-Path -LiteralPath $parent) -and
            ((Get-Item -LiteralPath $parent -Force).Attributes -band [IO.FileAttributes]::ReparsePoint)) {
            throw "Publisher output contains a link: $parent"
        }
        if ($parent -ieq $dist) { break }
    }
    if (Test-Path -LiteralPath $full) {
        foreach ($child in Get-ChildItem -LiteralPath $full -Force) {
            if ($child.Attributes -band [IO.FileAttributes]::ReparsePoint) {
                throw "Publisher output contains a link: $($child.FullName)"
            }
            if ($child.PSIsContainer) { Assert-RegularOutput $child.FullName }
        }
    }
}
Assert-RegularOutput (Join-Path $dist '.workshop-release.lock')
$lease = [IO.File]::Open((Join-Path $dist '.workshop-release.lock'), [IO.FileMode]::OpenOrCreate,
    [IO.FileAccess]::ReadWrite, [IO.FileShare]::None)
$stage = $null
try {
$stage = Join-Path $dist ('staging/Publisher-' + [guid]::NewGuid().ToString('N'))
Assert-RegularOutput $stage
$item = Join-Path $stage $name
$kit = Join-Path $stage 'publisher'
$zip = Join-Path $stage "$name.zip"
# Existing builder validates native DLLs, source roots, item ID, mount priority
# and publishable content, and confines replacement to a regular dist subtree.
& (Join-Path $PSScriptRoot 'New-WorkshopItem.ps1') -Native -Source $Source -OutDir $item -TestTag $TestTag | Out-Null
$id = (Get-Content -LiteralPath (Join-Path $repo 'workshop/ITEM_ID') -Raw).Trim()
if ($id -notmatch '^\d{6,12}$' -or -not (Test-Path -LiteralPath (Join-Path $item "$id.cfg"))) { throw 'Existing Workshop item ID is required for an update.' }
$buildLabel="Native Workshop release $version";if($TestTag) {$buildLabel+=" TEST $TestTag"}
[IO.File]::WriteAllText((Join-Path $item 'VRV Documents/BUILD_MODE'), "$buildLabel; see release notes for validation scope.`r`n", [Text.Encoding]::ASCII)
New-Item -ItemType Directory -Path $kit -Force | Out-Null
foreach ($file in @('title.txt','description.en.bbcode','description.ru.bbcode','changenotes.en.bbcode','changenotes.ru.bbcode')) {
    Copy-Item -LiteralPath (Join-Path $repo "workshop/steam/$file") -Destination $kit
}
Copy-Item -LiteralPath (Join-Path $repo "docs/releases/v$version.md") -Destination (Join-Path $kit 'RELEASE.md')
foreach($guide in @('UPDATE.md','FRESH_INSTALL_TEST.ru.md')) {
    $text=[IO.File]::ReadAllText((Join-Path $repo "workshop/$guide"))
    $guideVersion=[regex]::Match($text,'\b\d+\.\d+\.\d+[a-z]?\b').Value
    if($guideVersion) {$text=$text.Replace($guideVersion,$version)}
    [IO.File]::WriteAllText((Join-Path $kit $guide),$text,[Text.UTF8Encoding]::new($false))
}
$sums = @(Get-ChildItem -LiteralPath $item -Recurse -File | Sort-Object FullName | ForEach-Object {
    (Get-FileHash -LiteralPath $_.FullName -Algorithm SHA256).Hash.ToLowerInvariant() + '  ' + $_.FullName.Substring($item.Length+1).Replace('\','/')
})
[IO.File]::WriteAllText((Join-Path $kit 'ITEM_SHA256SUMS.txt'), ($sums -join "`r`n")+"`r`n", [Text.Encoding]::ASCII)
Compress-Archive -LiteralPath $item -DestinationPath $zip
$hash = (Get-FileHash -LiteralPath $zip -Algorithm SHA256).Hash.ToLowerInvariant()
[IO.File]::WriteAllText("$zip.sha256", "$hash  $name.zip`r`n", [Text.Encoding]::ASCII)

# A failed build above leaves the previous upload folder untouched. Rotate only
# complete local outputs, preserving every superseded byte outside the picker.
$archive = Join-Path $dist ('archive/Publisher-' + [DateTime]::Now.ToString('yyyyMMdd-HHmmss') + '-' + [guid]::NewGuid().ToString('N'))
Assert-RegularOutput $archive
$previous = @()
foreach ($entry in Get-ChildItem -LiteralPath $dist -Force) {
    if ($entry.Name -in @('workshop', 'releases') -or
        $entry.Name -match '^VRV(?:-\d+\.\d+\.\d+.*|-chaos-hotfix-\d+.*|\.zip(?:\.sha256)?|)$') {
        Assert-RegularOutput $entry.FullName
        $previous += $entry.FullName
    }
}
if($previous.Count) {
    New-Item -ItemType Directory -Path $archive | Out-Null
    foreach ($path in $previous) { Move-Item -LiteralPath $path -Destination $archive }
} else {$archive=$null}
$uploadRoot = Join-Path $dist 'workshop'
$handoffRoot = Join-Path $dist 'releases'
Assert-RegularOutput $uploadRoot
Assert-RegularOutput $handoffRoot
New-Item -ItemType Directory -Path $uploadRoot, $handoffRoot | Out-Null
$currentItem = Join-Path $uploadRoot $name
$currentKit = Join-Path $handoffRoot $name
$currentZip = Join-Path $dist "$name.zip"
foreach ($path in @($currentItem, $currentKit, $currentZip, "$currentZip.sha256")) {
    Assert-RegularOutput $path
    if (Test-Path -LiteralPath $path) { throw "Publisher output collision: $path" }
}
Move-Item -LiteralPath $item -Destination $currentItem
Move-Item -LiteralPath $kit -Destination $currentKit
Move-Item -LiteralPath $zip -Destination $currentZip
Move-Item -LiteralPath "$zip.sha256" -Destination "$currentZip.sha256"
# Make the exact prepared content inspectable from the source repository too.
# This records a local artifact, not a claim about what Steam has delivered.
Copy-Item -LiteralPath (Join-Path $currentKit 'ITEM_SHA256SUMS.txt') -Destination (Join-Path $repo 'workshop/CONTENT_SHA256SUMS.txt')
$prepared=[ordered]@{
    schema=1;version=$version;test_tag=$TestTag;item_id=$id;distribution='native Workshop; no external setup'
    status='prepared locally; Steam upload and fresh subscription not verified'
    archive='dist/VRV.zip';archive_sha256=$hash;files=$sums.Count
    content_inventory='workshop/CONTENT_SHA256SUMS.txt'
    content_inventory_sha256=(Get-FileHash -LiteralPath (Join-Path $currentKit 'ITEM_SHA256SUMS.txt') -Algorithm SHA256).Hash.ToLowerInvariant()
}
[IO.File]::WriteAllText((Join-Path $repo 'workshop/PREPARED_PACKAGE.json'),($prepared | ConvertTo-Json)+"`n",[Text.UTF8Encoding]::new($false))
Limit-VrvPublisherArchives -DistRoot $dist -Keep $archive
Clear-VrvPublisherStaging -DistRoot $dist -Except $stage
[ordered]@{version=$version;item_id=$id;item=$currentItem;zip=$currentZip;sha256=$hash;files=$sums.Count;handoff=$currentKit;previous_outputs=$archive} | ConvertTo-Json
} finally {
    try {
        if($stage -and (Test-Path -LiteralPath $stage)) {Remove-VrvPublisherStage -DistRoot $dist -Stage $stage}
    } finally {$lease.Dispose()}
}
