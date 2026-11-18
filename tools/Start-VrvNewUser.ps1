<#
.SYNOPSIS
Starts the installed local VRV Workshop item with a reusable test profile.

.DESCRIPTION
The item's config normally appends "VRV" to My Games\Battlezone Combat
Commander. This script temporarily points AppendToMyDocs at "VRVNewUser",
starts the game, waits for it to exit and restores the config. The test profile
is kept: the startup mission fills it with the package's first-start defaults,
and the next launch shows them in the main menu. Run vrv_flush_new_user.bat to
delete it and start from scratch.

Run vrv_latest_new_user.bat, which syncs the local payload first. A new test
profile gets a random VRV intro.dds made from the package's Splash JPEG (or a
fallback from the normal profile / build\splash): a first-ever start otherwise
shows the VSR dependency's splash and only writes VRV's random picture for the
next load.

-Fast starts the prepared game at once (/fast), so one launch reaches the
first mission. Without it the game opens its menu; the startup mission has
already filled the profile by then.

The test profile stands for a new player, so it follows the package's
first-start defaults: vrv-newuser-seed.txt in the profile records the defaults
it was seeded from, and when the package carries different ones (after
vrv_import_current_as_defaults.bat and a package build) every listed settings
file is seeded again. -KeepSettings keeps the profile's own settings instead.
#>
[CmdletBinding()]
param(
    [string]$GameDir = 'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R',
    [string]$ItemId = '3820486276',
    [string]$ProfileName = 'VRVNewUser',
    [string]$SplashProfile = (Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games\Battlezone Combat Commander\VRV'),
    [switch]$Fast,
    [switch]$NoSeed,
    [switch]$KeepSettings,
    # Test harness only: the folder that holds the profile. The game itself
    # always uses My Games\Battlezone Combat Commander.
    [string]$ProfileRoot
)

$ErrorActionPreference = 'Stop'
$target = [IO.Path]::GetFullPath((Join-Path $GameDir "..\..\workshop\content\624970\$ItemId"))
$cfg = Join-Path $target "$ItemId.cfg"
$backup = "$cfg.vrv-newuser-backup"
$documents = [Environment]::GetFolderPath('MyDocuments')
if ([string]::IsNullOrWhiteSpace($documents)) { throw 'The My Documents folder is not available.' }
if (-not $ProfileRoot) { $ProfileRoot = Join-Path $documents 'My Games\Battlezone Combat Commander' }
$profilePath = Join-Path $ProfileRoot $ProfileName
$appId = Join-Path $GameDir 'steam_appid.txt'
$appIdBackup = "$appId.vrv-newuser-backup"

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
# config and app id back before taking this run's backups.
if (Test-Path -LiteralPath $backup) { Move-Item -LiteralPath $backup -Destination $cfg -Force }
if (Test-Path -LiteralPath $appIdBackup) { Move-Item -LiteralPath $appIdBackup -Destination $appId -Force }
Copy-Item -LiteralPath $cfg -Destination $backup -Force
if (Test-Path -LiteralPath $appId) { Copy-Item -LiteralPath $appId -Destination $appIdBackup -Force }
# The game is launched directly so Steam cannot append the player's launch
# options (the owner keeps /edit there). Without this file the exe restarts
# itself through Steam.
[IO.File]::WriteAllText($appId, "624970`r`n", [Text.ASCIIEncoding]::new())

$started = $false
try {
    $old = 'AppendToMyDocs("VRV")'
    $new = "AppendToMyDocs(`"$ProfileName`")"
    $text = [IO.File]::ReadAllText($cfg)
    if (-not $text.Contains($old)) {
        throw "The installed config has no $old line: $cfg"
    }
    [IO.File]::WriteAllText($cfg, $text.Replace($old, $new), [Text.UTF8Encoding]::new($false))

    # A brand-new profile has no intro.dds. The game would show the VSR
    # dependency's splash before VrvPrepare can write VRV's next one, so seed
    # it with a random splash from this package. This is the same JPEG -> BC7
    # sRGB conversion the mission does in flight (SplashScreen.cpp); texconv
    # is only the test harness's encoder.
    $needsSplash = -not (Test-Path -LiteralPath (Join-Path $profilePath 'addon\Splash\intro.dds')) -and
        -not (Test-Path -LiteralPath (Join-Path $profilePath 'addon\VRV Splash\intro.dds'))
    if ($needsSplash) {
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
    } else {
        Write-Host "Keeping the existing test profile: $profilePath"
    }

    # The engine reads UserPrefs (music, volumes, player name) before any
    # mission DLL runs, and writes its in-memory copy back on exit. A profile
    # that has no VRV settings yet is therefore seeded from the package's
    # first-start files before the game starts, so the first launch already
    # looks and sounds like the imported profile. A kept profile is seeded
    # again when the package's defaults changed (T-862: imported bullethole
    # settings never reached a VRVNewUser made from an older package).
    # -NoSeed leaves that to the startup mission (VrvPrepare) for testing the
    # DLL path alone.
    if (-not $NoSeed) {
        $defaultsRoot = Join-Path $target 'VRV'
        $defaultsList = Join-Path $defaultsRoot 'vrv_defaults.list'
        $freshProfile = -not (Test-Path -LiteralPath (Join-Path $profilePath 'VRV-prefs.txt')) -and
            -not (Test-Path -LiteralPath (Join-Path $profilePath 'VRV-hud.txt'))
        if (Test-Path -LiteralPath $defaultsList -PathType Leaf) {
            $profileFull = [IO.Path]::GetFullPath($profilePath).TrimEnd('\') + '\'
            $pairs = @()
            $fingerprint = @('vrv_defaults.list|' + (Get-FileHash -LiteralPath $defaultsList -Algorithm SHA256).Hash)
            foreach ($line in [IO.File]::ReadAllLines($defaultsList)) {
                if ([string]::IsNullOrWhiteSpace($line) -or $line.StartsWith('#')) { continue }
                $bar = $line.IndexOf('|')
                if ($bar -lt 1) { continue }
                $sourceName = $line.Substring(0, $bar)
                $targetName = $line.Substring($bar + 1)
                if ($targetName -match '(^[\\/])|(^[A-Za-z]:)|(\.\.)') { continue }
                $source = Join-Path $defaultsRoot $sourceName
                $destination = [IO.Path]::GetFullPath((Join-Path $profilePath $targetName))
                if (-not $destination.StartsWith($profileFull, [StringComparison]::OrdinalIgnoreCase)) { continue }
                if (-not (Test-Path -LiteralPath $source -PathType Leaf)) {
                    throw "First-start file missing from the package: $source"
                }
                $pairs += ,@($source, $destination)
                $fingerprint += $sourceName + '|' + (Get-FileHash -LiteralPath $source -Algorithm SHA256).Hash
            }
            $seed = [BitConverter]::ToString([Security.Cryptography.SHA256]::Create().ComputeHash(
                [Text.Encoding]::UTF8.GetBytes($fingerprint -join "`n"))).Replace('-', '')
            $seedRecord = Join-Path $profilePath 'vrv-newuser-seed.txt'
            $recorded = if (Test-Path -LiteralPath $seedRecord -PathType Leaf) { [IO.File]::ReadAllText($seedRecord).Trim() } else { '' }
            if ($freshProfile -or (($recorded -ne $seed) -and -not $KeepSettings)) {
                foreach ($pair in $pairs) {
                    New-Item -ItemType Directory -Force -Path (Split-Path $pair[1] -Parent) | Out-Null
                    Copy-Item -LiteralPath $pair[0] -Destination $pair[1] -Force
                }
                New-Item -ItemType Directory -Force -Path $profilePath | Out-Null
                [IO.File]::WriteAllText($seedRecord, $seed + "`r`n", [Text.ASCIIEncoding]::new())
                if ($freshProfile) { Write-Host "Seeded $($pairs.Count) first-start files before launch." }
                else { Write-Host "The package's first-start defaults changed: seeded $($pairs.Count) settings files again (-KeepSettings keeps the profile's own)." }
            } elseif ($recorded -ne $seed) {
                Write-Host "The package's first-start defaults changed; -KeepSettings keeps this profile's settings."
            }
        }
    }

    # The Announcer cache is local, per profile and deliberately not in the
    # Workshop item (the voice clips are not redistributable). Without this
    # step the test profile opens the panel with "0 valid files" and no voice
    # ever plays. Prepare it from the repository's local sound folders.
    $voicePreparer = Join-Path $PSScriptRoot 'Prepare-LocalCombatSounds.ps1'
    if (Test-Path -LiteralPath $voicePreparer -PathType Leaf) {
        try {
            & $voicePreparer -Profile $ProfileName
        } catch {
            throw "Announcer local voice preparation failed: $($_.Exception.Message)"
        }
    } else {
        Write-Warning "Announcer voice preparer not found: $voicePreparer"
    }

    $arguments = @('/nointro')
    if ($Fast) { $arguments += '/fast' }
    $game = Start-Process -FilePath (Join-Path $GameDir 'battlezone2.exe') -ArgumentList $arguments -WorkingDirectory $GameDir -PassThru
    $started = $true
    $deadline = (Get-Date).AddSeconds(120)
    while (-not (Get-Process -Name battlezone2 -ErrorAction SilentlyContinue)) {
        if ($game.HasExited) {
            throw "Battlezone exited before starting (exit code $($game.ExitCode)). Check $profilePath\VRV.log."
        }
        if ((Get-Date) -gt $deadline) { throw 'Battlezone did not start within 120 seconds.' }
        Start-Sleep -Seconds 1
    }
    Write-Host 'Game started; close it when done. The test profile is not deleted.'
    while (Get-Process -Name battlezone2 -ErrorAction SilentlyContinue) {
        Start-Sleep -Seconds 2
    }
} finally {
    if (Test-Path -LiteralPath $backup) { Move-Item -LiteralPath $backup -Destination $cfg -Force }
    if (Test-Path -LiteralPath $appId) { Remove-Item -LiteralPath $appId -Force }
    if (Test-Path -LiteralPath $appIdBackup) { Move-Item -LiteralPath $appIdBackup -Destination $appId -Force }
    if ($started) {
        Write-Host 'The installed VRV config and app id are restored.'
    }
}
Write-Host "Test profile kept: $profilePath"
Write-Host 'The next launch reads the imported settings; run vrv_flush_new_user.bat to delete it.'
