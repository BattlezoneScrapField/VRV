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
# A mission DLL copied into the profile's addon folder outranks the mod's own
# files, because the addon stream mounts first. Such a copy then runs instead
# of this payload: an older Strategy02 without the native router loads every
# Instant Action map as an empty strategy mission (nothing spawns). Debug
# copies left there by hand are removed; only VRV's five stock names are
# touched and links are refused.
$missions=Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games/Battlezone Combat Commander/VRV/addon/Missions'
foreach($name in @('Strategy02.dll','Instant.dll','deathmatch01.dll','mpinstant.dll','StratCTF.dll')) {
    $file=Join-Path $missions $name
    if(-not(Test-Path -LiteralPath $file -PathType Leaf)) {continue}
    if((Get-Item -LiteralPath $file -Force).Attributes -band [IO.FileAttributes]::ReparsePoint) {throw "Refusing to remove a linked addon file: $file"}
    Remove-Item -LiteralPath $file -Force
    Write-Host "Removed a profile addon copy that would outrank the payload: $name"
}
if(-not $OutDir) {$OutDir=Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games/Battlezone Combat Commander/VRV/addon/VRVBuildLabel'}
$OutDir=[IO.Path]::GetFullPath($OutDir)
for($parent=$OutDir;$parent;$parent=Split-Path $parent -Parent) {
    if((Test-Path -LiteralPath $parent) -and ((Get-Item -LiteralPath $parent -Force).Attributes -band [IO.FileAttributes]::ReparsePoint)) {throw 'Menu output path contains a link.'}
}
# Since VRV ships its own main menu (New-MainMenu.ps1) it carries the label
# itself; an older generated copy in the profile would outrank it.
if(Test-Path -LiteralPath (Join-Path $ItemDir 'VRV/Config/Shell/bzshell.cfg') -PathType Leaf) {
    $old=Join-Path $OutDir 'bzshell.cfg'
    if((Test-Path -LiteralPath $old -PathType Leaf) -and ([IO.File]::ReadAllText($old)).StartsWith('// VRV local shell label;')) {Remove-Item -LiteralPath $old -Force; Write-Host 'Removed the old generated menu label: VRV ships its own main menu.'}
    return
}
$output=Join-Path $OutDir 'bzshell.cfg'
if((Test-Path -LiteralPath $output) -and ((Get-Item -LiteralPath $output -Force).Attributes -band [IO.FileAttributes]::ReparsePoint)) {throw 'Menu output file is a link.'}
if((Test-Path -LiteralPath $output) -and -not ([IO.File]::ReadAllText($output)).StartsWith('// VRV local shell label;')) {throw 'Refusing to replace an unowned menu file.'}
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
[IO.File]::WriteAllBytes($output,[Text.Encoding]::GetEncoding(28591).GetBytes($generated))
Write-Host "Main menu: $caption"
