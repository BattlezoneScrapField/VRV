<#
.SYNOPSIS
Copies the imported first-start defaults into the installed test item and
removes leftover publisher staging.

.DESCRIPTION
vrv_latest_new_user.bat mirrors dist\workshop\VRV into the installed Workshop
item before every new-user test. When newer defaults were imported with
vrv_import_current_as_defaults.bat but the package was not rebuilt yet, that
mirror still carries the older packaged defaults, and Test-DefaultsPackaged
asks the launcher for a full package build. This script puts only the
mod\Data\vrv_defaults* files over the installed item's VRV folder, so the
test starts from the imported settings in seconds instead of copying the
whole package and its ZIP again. A build that was interrupted leaves its
staging folder behind; the folder is removed here while the release lock is
free.

The local upload folder, its ZIP and the publisher handoff are deliberately
left untouched: they no longer match the imported defaults, so run
vrv_build_latest.bat before uploading anything.
#>
[CmdletBinding()]
param(
    [string]$Root,
    [Parameter(Mandatory)][string]$Target
)

$ErrorActionPreference = 'Stop'
if (-not $Root) { $Root = Split-Path $PSScriptRoot -Parent }
$Root = [IO.Path]::GetFullPath($Root).TrimEnd('\')
$Target = [IO.Path]::GetFullPath($Target).TrimEnd('\')

function Assert-NoLink([string]$Path, [string]$Label) {
    $item = Get-Item -LiteralPath $Path -Force -ErrorAction SilentlyContinue
    if (-not $item) { throw "$Label not found: $Path" }
    if ($item.Attributes -band [IO.FileAttributes]::ReparsePoint) { throw "$Label contains a link: $Path" }
    $item
}

function Get-Defaults([string]$Folder) {
    if (-not (Test-Path -LiteralPath $Folder -PathType Container)) { return @() }
    @(Get-ChildItem -LiteralPath $Folder -File -Force |
        Where-Object { $_.Name -cmatch '^vrv_defaults(?:_[0-9]{4}\.bin|\.list)$' } |
        Sort-Object Name)
}

$sourceFolder = Join-Path $Root 'mod\Data'
$targetRoot = Join-Path $Target 'VRV'
Assert-NoLink $sourceFolder 'The imported defaults folder' | Out-Null
Assert-NoLink $Target 'The installed Workshop item' | Out-Null
Assert-NoLink $targetRoot 'The installed item data' | Out-Null

$imported = Get-Defaults $sourceFolder
if ($imported.Count -gt 0) {
    $packaged = @(Get-Defaults $targetRoot)
    $byName = @{}
    foreach ($file in $packaged) { $byName[$file.Name] = $file }
    $copied = 0
    $removed = 0
    foreach ($file in $imported) {
        if ($file.Attributes -band [IO.FileAttributes]::ReparsePoint) {
            throw "The imported defaults contain a link: $($file.FullName)"
        }
        $destination = Join-Path $targetRoot $file.Name
        $same = $false
        if ($byName.ContainsKey($file.Name)) {
            if ($byName[$file.Name].Attributes -band [IO.FileAttributes]::ReparsePoint) {
                throw "The installed item data contains a link: $($byName[$file.Name].FullName)"
            }
            $same = (Get-FileHash -LiteralPath $file.FullName -Algorithm SHA256).Hash -eq
                (Get-FileHash -LiteralPath $destination -Algorithm SHA256).Hash
        }
        if (-not $same) {
            [IO.File]::Copy($file.FullName, $destination, $true)
            ++$copied
        }
    }
    $wanted = @{}
    foreach ($file in $imported) { $wanted[$file.Name] = $true }
    foreach ($file in $packaged) {
        if (-not $wanted.ContainsKey($file.Name)) {
            if ($file.Attributes -band [IO.FileAttributes]::ReparsePoint) {
                throw "The installed item data contains a link: $($file.FullName)"
            }
            Remove-Item -LiteralPath $file.FullName -Force
            ++$removed
        }
    }
    if ($copied -or $removed) {
        Write-Host "First-start defaults: $copied file(s) updated, $removed stale file(s) removed."
    } else {
        Write-Host 'First-start defaults: the installed item already has them.'
    }
} else {
    Write-Host 'First-start defaults: none imported; the installed item is unchanged.'
}

# A package build keeps its work in dist\staging and removes it on success.
# An interrupted build (a closed console, a crash) leaves the folder behind;
# remove it only when no build holds the release lock.
$dist = Join-Path $Root 'dist'
$staging = Join-Path $dist 'staging'
if (Test-Path -LiteralPath $staging -PathType Container) {
    $lease = $null
    try {
        $lease = [IO.File]::Open((Join-Path $dist '.workshop-release.lock'),
            [IO.FileMode]::OpenOrCreate, [IO.FileAccess]::ReadWrite, [IO.FileShare]::None)
    } catch [IO.IOException] {
        Write-Host 'A package build is running; leftover staging is left alone.'
    }
    if ($lease) {
        try {
            . (Join-Path $PSScriptRoot 'WorkshopOutputRetention.ps1')
            $before = @(Get-ChildItem -LiteralPath $staging -Directory -Force |
                Where-Object { $_.Name -cmatch '^Publisher-[a-f0-9]{32}$' }).Count
            Clear-VrvPublisherStaging -DistRoot $dist
            if ($before) { Write-Host "Removed $before leftover publisher staging folder(s)." }
        } catch {
            # Housekeeping must not keep a test launch waiting or fail it: a
            # locked or irregular folder is reported, never forced through.
            Write-Warning "Leftover publisher staging was left alone: $($_.Exception.Message)"
        } finally {
            $lease.Dispose()
        }
    }
}
