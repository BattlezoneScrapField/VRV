<#
.SYNOPSIS
Starts the installed local VRV Workshop item with a throwaway profile.

.DESCRIPTION
The item's config normally appends "VRV" to My Games\Battlezone Combat
Commander. This script temporarily points AppendToMyDocs at "VRVNewUser",
starts the game, waits for it to exit, restores the config and deletes that
profile. The owner's normal VRV profile is never touched, so every run sees
the same first-run defaults.

Run vrv_latest_new_user.bat, which syncs the local payload first.
#>
[CmdletBinding()]
param(
    [string]$GameDir = 'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R',
    [string]$ItemId = '3820486276',
    [string]$ProfileName = 'VRVNewUser'
)

$ErrorActionPreference = 'Stop'
$target = [IO.Path]::GetFullPath((Join-Path $GameDir "..\..\workshop\content\624970\$ItemId"))
$cfg = Join-Path $target "$ItemId.cfg"
$backup = "$cfg.vrv-newuser-backup"
$documents = [Environment]::GetFolderPath('MyDocuments')
if ([string]::IsNullOrWhiteSpace($documents)) { throw 'The My Documents folder is not available.' }
$profilePath = Join-Path $documents "My Games\Battlezone Combat Commander\$ProfileName"

if ($ProfileName -notmatch '^[A-Za-z0-9][A-Za-z0-9 _-]{0,31}$') {
    throw "Invalid profile name: $ProfileName"
}
if (-not (Test-Path -LiteralPath $cfg -PathType Leaf)) {
    throw "The installed VRV config was not found: $cfg"
}
if (Get-Process -Name battlezone2 -ErrorAction SilentlyContinue) {
    throw 'Close Battlezone Combat Commander before testing.'
}

# A previous run may have been interrupted after the patch. Put its original
# config back before taking this run's backup.
if (Test-Path -LiteralPath $backup) {
    Move-Item -LiteralPath $backup -Destination $cfg -Force
}
Copy-Item -LiteralPath $cfg -Destination $backup -Force
$started = $false
try {
    $old = 'AppendToMyDocs("VRV")'
    $new = "AppendToMyDocs(`"$ProfileName`")"
    $text = [IO.File]::ReadAllText($cfg)
    if (-not $text.Contains($old)) {
        throw "The installed config has no $old line: $cfg"
    }
    $text = $text.Replace($old, $new)
    [IO.File]::WriteAllText($cfg, $text, [Text.UTF8Encoding]::new($false))

    if (Test-Path -LiteralPath $profilePath) {
        Remove-Item -LiteralPath $profilePath -Recurse -Force
    }
    Write-Host "New-user profile: $profilePath"
    Write-Host 'It will be deleted when the game exits; the VRV config is restored.'

    $steam = 'V:\__STORE_V\_SOFT\Steam\steam.exe'
    if (Test-Path -LiteralPath $steam) {
        Start-Process -FilePath $steam -ArgumentList '-applaunch', '624970', '/nointro'
    } else {
        Start-Process -FilePath (Join-Path $GameDir 'battlezone2.exe') -ArgumentList '/nointro'
    }
    $started = $true
    $deadline = (Get-Date).AddSeconds(120)
    while (-not (Get-Process -Name battlezone2 -ErrorAction SilentlyContinue)) {
        if ((Get-Date) -gt $deadline) { throw 'Battlezone did not start within 120 seconds.' }
        Start-Sleep -Seconds 1
    }
    while (Get-Process -Name battlezone2 -ErrorAction SilentlyContinue) {
        Start-Sleep -Seconds 2
    }
} finally {
    if (Test-Path -LiteralPath $backup) {
        Move-Item -LiteralPath $backup -Destination $cfg -Force
    }
    if (Test-Path -LiteralPath $profilePath) {
        Remove-Item -LiteralPath $profilePath -Recurse -Force
    }
    if ($started) {
        Write-Host 'Temporary profile removed; the installed VRV config is restored.'
    }
}
