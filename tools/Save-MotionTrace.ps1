<# Preserve the prior closed session before the local launcher starts another. #>
[CmdletBinding()]
param([string]$LogPath,[string]$OutDir)
$ErrorActionPreference='Stop'
$profiles=Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games/Battlezone Combat Commander'
if(-not $LogPath) {$LogPath=Join-Path $profiles 'VRV/VRV.log'}
if(-not(Test-Path -LiteralPath $LogPath -PathType Leaf)) {return}
$LogPath=(Resolve-Path -LiteralPath $LogPath).Path
if($LogPath.StartsWith([IO.Path]::GetFullPath($profiles).TrimEnd('\')+'\',[StringComparison]::OrdinalIgnoreCase) -and
    @(Get-Process battlezone2 -ErrorAction SilentlyContinue).Count) {throw 'Close the game before preserving its active profile motion log.'}
$text=[IO.File]::ReadAllText($LogPath)
if($text -notmatch '(?m)^MotionTrace start v=1 ') {return}
if(-not $OutDir) {$OutDir=Join-Path (Split-Path $PSScriptRoot -Parent) 'dist/diagnostics'}
$OutDir=[IO.Path]::GetFullPath($OutDir)
New-Item -ItemType Directory -Path $OutDir -Force | Out-Null
$hash=(Get-FileHash -LiteralPath $LogPath -Algorithm SHA256).Hash.ToLowerInvariant()
$saved=Join-Path $OutDir ('VRV-motion-'+$hash.Substring(0,16)+'.log')
if(Test-Path -LiteralPath $saved) {
    if((Get-FileHash -LiteralPath $saved -Algorithm SHA256).Hash.ToLowerInvariant() -ne $hash) {throw 'Motion archive name already contains different bytes.'}
} else {Copy-Item -LiteralPath $LogPath -Destination $saved}
$summary=& (Join-Path $PSScriptRoot 'Read-MotionTrace.ps1') -LogPath $saved
$report=[IO.Path]::ChangeExtension($saved,'.json')
[IO.File]::WriteAllText($report,($summary | ConvertTo-Json -Depth 6),[Text.UTF8Encoding]::new($false))
[pscustomobject]@{Log=$saved;Report=$report;SHA256=$hash}
