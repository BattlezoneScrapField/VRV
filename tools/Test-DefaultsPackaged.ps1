<#
.SYNOPSIS
Tells whether the upload folder carries the imported first-start defaults.

.DESCRIPTION
vrv_import_current_as_defaults.bat writes mod\Data\vrv_defaults.list and its
vrv_defaults_NNNN.bin files; only a package build copies them into
dist\workshop\VRV\VRV. vrv_latest_new_user.bat runs this check before it syncs
the package, so a new-user test never starts from older defaults (T-862).

Exit codes: 0 the package has the same defaults (or none were imported),
3 the package's defaults differ or are missing, 1 error.
#>
[CmdletBinding()]
param([string]$Root)

$ErrorActionPreference = 'Stop'
try {
    # Windows PowerShell initializes PSScriptRoot after parameter defaults.
    if (-not $Root) { $Root = Split-Path $PSScriptRoot -Parent }
    function Get-Defaults([string]$Folder) {
        if (-not (Test-Path -LiteralPath $Folder -PathType Container)) { return @() }
        @(Get-ChildItem -LiteralPath $Folder -File -Force |
            Where-Object { $_.Name -cmatch '^vrv_defaults(?:_[0-9]{4}\.bin|\.list)$' } |
            Sort-Object Name |
            ForEach-Object { $_.Name + '|' + (Get-FileHash -LiteralPath $_.FullName -Algorithm SHA256).Hash })
    }
    $imported = Get-Defaults (Join-Path $Root 'mod\Data')
    if ($imported.Count -eq 0) { exit 0 }
    $packaged = Get-Defaults (Join-Path $Root 'dist\workshop\VRV\VRV')
    if (($imported -join "`n") -ceq ($packaged -join "`n")) { exit 0 }
    Write-Host 'The imported first-start defaults (mod\Data) are not in the package yet.'
    exit 3
} catch {
    Write-Host "Defaults check failed: $($_.Exception.Message)"
    exit 1
}
