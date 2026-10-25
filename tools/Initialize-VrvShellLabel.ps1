<# Local test-launcher adapter. Generated upstream UI stays in the local profile. #>
[CmdletBinding()]
param([Parameter(Mandatory)][string]$BzDir,[Parameter(Mandatory)][string]$ItemDir,[string]$OutDir)
$ErrorActionPreference='Stop'
$fragment=Join-Path $ItemDir 'VRV/Config/Shell/vrv_shell_build_label.cfg'
if(-not(Test-Path -LiteralPath $fragment -PathType Leaf)) {throw 'Packaged VRV menu label is missing; rebuild the local payload.'}
$stock=Join-Path $BzDir 'bz2r_res/config/shell/bzshell.cfg'
$vsr=Join-Path $BzDir '../../workshop/content/624970/1325933293/VSR'
$original=Get-ChildItem -LiteralPath $vsr -Recurse -File -Filter 'bzshell.cfg' | Select-Object -First 1
if($original) {$stock=$original.FullName}
$text=[Text.Encoding]::GetEncoding(28591).GetString([IO.File]::ReadAllBytes($stock))
$main=[regex]::Matches($text,'CreateControl\s*\(\s*"ShellMain"\s*,\s*"WINDOW"\s*\)\s*\{')
if($main.Count -ne 1) {throw 'Expected exactly one original ShellMain window.'}
if($text.Contains('"VrvBuildLabel"')) {throw 'The source menu already contains a VRV build label.'}
$at=$main[0].Index+$main[0].Length
$own=[IO.File]::ReadAllText($fragment)
$caption=([IO.File]::ReadAllText((Join-Path $ItemDir 'VRV/Config/vrv_build.txt'))).Trim()
$generated='// VRV local shell label; generated from installed originals, never distribute.'+"`r`n"+
    $text.Insert($at,"`r`n"+$own+"`r`n")+"`r`n"+'Log("VRV shell build: '+$caption+'");'+"`r`n"
if(-not $OutDir) {$OutDir=Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games/Battlezone Combat Commander/VRV/addon/VRVBuildLabel'}
$OutDir=[IO.Path]::GetFullPath($OutDir)
for($parent=$OutDir;$parent;$parent=Split-Path $parent -Parent) {
    if((Test-Path -LiteralPath $parent) -and ((Get-Item -LiteralPath $parent -Force).Attributes -band [IO.FileAttributes]::ReparsePoint)) {throw 'Menu output path contains a link.'}
}
$output=Join-Path $OutDir 'bzshell.cfg'
if((Test-Path -LiteralPath $output) -and ((Get-Item -LiteralPath $output -Force).Attributes -band [IO.FileAttributes]::ReparsePoint)) {throw 'Menu output file is a link.'}
if((Test-Path -LiteralPath $output) -and -not ([IO.File]::ReadAllText($output)).StartsWith('// VRV local shell label;')) {throw 'Refusing to replace an unowned menu file.'}
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
[IO.File]::WriteAllBytes($output,[Text.Encoding]::GetEncoding(28591).GetBytes($generated))
Write-Host "Main menu: $caption"
