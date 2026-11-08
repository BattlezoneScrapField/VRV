<#
.SYNOPSIS
Deletes the reusable VRV new-user test profile.

.DESCRIPTION
vrv_latest_new_user.bat keeps its VRVNewUser profile so the imported settings
can be inspected on the next launch. This removes that profile and restores
the installed item's config if an interrupted test left it patched. The normal
VRV profile is never touched.
#>
[CmdletBinding()]
param(
    [string]$GameDir = 'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R',
    [string]$ItemId = '3820486276',
    [string]$ProfileName = 'VRVNewUser'
)

$ErrorActionPreference = 'Stop'
$documents = [Environment]::GetFolderPath('MyDocuments')
if ([string]::IsNullOrWhiteSpace($documents)) { throw 'The My Documents folder is not available.' }
if ($ProfileName -notmatch '^[A-Za-z0-9][A-Za-z0-9 _-]{0,31}$') {
    throw "Invalid profile name: $ProfileName"
}
if ($ProfileName -eq 'VRV') {
    throw 'Refusing to delete the normal VRV profile.'
}
if (Get-Process -Name battlezone2 -ErrorAction SilentlyContinue) {
    throw 'Close Battlezone Combat Commander before deleting the test profile.'
}

$target = [IO.Path]::GetFullPath((Join-Path $GameDir "..\..\workshop\content\624970\$ItemId"))
$cfg = Join-Path $target "$ItemId.cfg"
$backup = "$cfg.vrv-newuser-backup"
$appId = Join-Path $GameDir 'steam_appid.txt'
$appIdBackup = "$appId.vrv-newuser-backup"

if (Test-Path -LiteralPath $backup) {
    Move-Item -LiteralPath $backup -Destination $cfg -Force
    Write-Host 'The installed VRV config is restored from the test backup.'
} elseif (Test-Path -LiteralPath $cfg -PathType Leaf) {
    $patched = "AppendToMyDocs(`"$ProfileName`")"
    $text = [IO.File]::ReadAllText($cfg)
    if ($text.Contains($patched)) {
        [IO.File]::WriteAllText($cfg, $text.Replace($patched, 'AppendToMyDocs("VRV")'), [Text.UTF8Encoding]::new($false))
        Write-Host 'The installed VRV config is restored to the normal profile.'
    }
}

if (Test-Path -LiteralPath $appIdBackup) {
    if (Test-Path -LiteralPath $appId) { Remove-Item -LiteralPath $appId -Force }
    Move-Item -LiteralPath $appIdBackup -Destination $appId -Force
    Write-Host 'The previous steam_appid.txt is restored.'
} elseif (Test-Path -LiteralPath $appId -PathType Leaf) {
    # Only the test's own app id is removed.
    if (([IO.File]::ReadAllText($appId)).Trim() -eq '624970') {
        Remove-Item -LiteralPath $appId -Force
    }
}

$profilePath = Join-Path $documents "My Games\Battlezone Combat Commander\$ProfileName"
if (Test-Path -LiteralPath $profilePath) {
    Remove-Item -LiteralPath $profilePath -Recurse -Force
    Write-Host "Test profile deleted: $profilePath"
} else {
    Write-Host "No test profile to delete: $profilePath"
}
