<# Reports loader prerequisites and the reviewed native-layout guard; never loads the game/DLLs. #>
[CmdletBinding()]
param(
    [string]$GameExe='V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R\battlezone2.exe',
    [string]$DllDirectory=(Join-Path (Split-Path $PSScriptRoot -Parent) 'build\native'),
    [string]$ReportPath
)
$ErrorActionPreference='Stop'
. (Join-Path $PSScriptRoot 'EngineCompatibility.ps1')
$guard=[IO.File]::ReadAllText((Join-Path (Split-Path $PSScriptRoot -Parent) 'src\shared\EngineMessages.h'))
$stamp=[regex]::Match($guard,'EngineTimestamp\s*=\s*0x([a-fA-F0-9]+)').Groups[1].Value
$size=[regex]::Match($guard,'EngineImageSize\s*=\s*0x([a-fA-F0-9]+)').Groups[1].Value
if(-not $stamp -or -not $size) {throw 'Canonical native layout metadata was not found.'}
$dlls=@('Strategy02','Instant','deathmatch01','mpinstant','StratCTF','VrvPrepare') | ForEach-Object {Join-Path $DllDirectory ($_+'.dll')}
$report=Get-VrvEngineCompatibility $GameExe $dlls (Find-VrvDumpbin) 'battlezone2.exe' ([Convert]::ToUInt32($stamp,16)) ([Convert]::ToUInt32($size,16))
$json=$report | ConvertTo-Json -Depth 8
if($ReportPath) {
    $path=[IO.Path]::GetFullPath($ReportPath)
    New-Item -ItemType Directory -Path (Split-Path $path -Parent) -Force | Out-Null
    [IO.File]::WriteAllText($path,$json+"`r`n",[Text.UTF8Encoding]::new($false))
}
$json
