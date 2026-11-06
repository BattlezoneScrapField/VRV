<#
.SYNOPSIS
Starts the installed local VRV Workshop item with a throwaway profile.

.DESCRIPTION
The item's config normally appends "VRV" to My Games\Battlezone Combat
Commander. This script temporarily points AppendToMyDocs at "VRVNewUser",
starts the game, waits for it to exit, restores the config and deletes that
profile. The owner's normal VRV profile is never touched, so every run sees
the same first-run defaults.

Run vrv_latest_new_user.bat, which syncs the local payload first. The throwaway
profile gets a random VRV intro.dds made from the package's Splash JPEG (or a
fallback from the normal profile / build\splash) first: a first-ever start
otherwise shows the VSR dependency's splash and only writes VRV's random
picture for the next load.
#>
[CmdletBinding()]
param(
    [string]$GameDir = 'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R',
    [string]$ItemId = '3820486276',
    [string]$ProfileName = 'VRVNewUser',
    [string]$SplashProfile = (Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games\Battlezone Combat Commander\VRV')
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
if ($ProfileName -eq 'VRV') {
    throw 'The new-user test needs a profile other than the normal VRV profile.'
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
    # A brand-new profile has no intro.dds. The game would show the VSR
    # dependency's splash before VrvPrepare can write VRV's next one, so seed
    # the throwaway profile with a random splash from this package. This is
    # the same JPEG -> BC7 sRGB conversion the mission does in flight
    # (SplashScreen.cpp); texconv is only the test harness's encoder.
    $splashDds = $null
    $splashLabel = ''
    $packageSplash = Join-Path $target 'VRV\Splash'
    $texconv = Join-Path (Split-Path $PSScriptRoot -Parent) 'tools\DirectXTex\texconv.exe'
    if ((Test-Path -LiteralPath $packageSplash -PathType Container) -and
        (Test-Path -LiteralPath $texconv -PathType Leaf)) {
        $jpg = @(Get-ChildItem -LiteralPath $packageSplash -File -Filter 'vrv_splash*.jpg' | Sort-Object Name) | Get-Random
        if ($jpg) {
            $temp = Join-Path ([IO.Path]::GetTempPath()) ('VRVNewUserSplash-' + [guid]::NewGuid().ToString('N'))
            New-Item -ItemType Directory -Force -Path $temp | Out-Null
            try {
                & $texconv -nologo -y -f BC7_UNORM_SRGB -srgb -m 1 -o $temp $jpg.FullName | Out-Null
                $encoded = Join-Path $temp ($jpg.BaseName + '.dds')
                if (($LASTEXITCODE -eq 0) -and (Test-Path -LiteralPath $encoded -PathType Leaf)) {
                    $splashDds = Join-Path $temp 'intro.dds'
                    Copy-Item -LiteralPath $encoded -Destination $splashDds -Force
                    $splashLabel = $jpg.Name
                }
            } catch {
                Write-Warning "Random splash conversion failed: $($_.Exception.Message)"
            } finally {
                if (-not $splashLabel) { Remove-Item -LiteralPath $temp -Recurse -Force -ErrorAction SilentlyContinue }
            }
        }
    }
    if (-not $splashDds) {
        # A normal profile's last VRV picture is the fallback; never the VSR
        # dependency's own intro.dds.
        $vsrIntro = Join-Path $GameDir '..\..\workshop\content\624970\1325933293\VSR\Extras\intro.dds'
        $vsrHash = if (Test-Path -LiteralPath $vsrIntro -PathType Leaf) {
            (Get-FileHash -LiteralPath $vsrIntro -Algorithm SHA256).Hash
        } else { '' }
        $seedRoot = @(@(
            (Join-Path $SplashProfile 'addon\Splash'),
            (Join-Path $SplashProfile 'addon\VRV Splash'),
            (Join-Path (Split-Path $PSScriptRoot -Parent) 'build\splash')
        ) | Where-Object {
            $dds = Join-Path $_ 'intro.dds'
            if (-not (Test-Path -LiteralPath $dds -PathType Leaf)) { return $false }
            if (-not $vsrHash) { return $true }
            return (Get-FileHash -LiteralPath $dds -Algorithm SHA256).Hash -ne $vsrHash
        }) | Get-Random
        if ($seedRoot) {
            $splashDds = Join-Path $seedRoot 'intro.dds'
            $splashLabel = $seedRoot
        }
    }
    if ($splashDds) {
        foreach ($folder in @('Splash', 'VRV Splash')) {
            $destination = Join-Path $profilePath "addon\$folder"
            New-Item -ItemType Directory -Force -Path $destination | Out-Null
            Copy-Item -LiteralPath $splashDds -Destination (Join-Path $destination 'intro.dds') -Force
            $text = Join-Path (Split-Path $splashDds -Parent) 'intro.txt'
            if (Test-Path -LiteralPath $text -PathType Leaf) {
                Copy-Item -LiteralPath $text -Destination (Join-Path $destination 'intro.txt') -Force
            }
        }
        Write-Host "VRV splash seed: $splashLabel"
        if ($splashLabel -match '\.jpg$') { Remove-Item -LiteralPath (Split-Path $splashDds -Parent) -Recurse -Force -ErrorAction SilentlyContinue }
    } else {
        Write-Warning 'No VRV splash seed found; this first start shows the VSR dependency splash.'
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
