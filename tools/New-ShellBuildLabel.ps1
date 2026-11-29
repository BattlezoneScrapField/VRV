<# Generate only VRV-owned shell additions; the original menu stays in the installed game. #>
[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$Version,
    [Parameter(Mandatory)][string]$ItemId,
    [Parameter(Mandatory)][string]$DataDir,
    [ValidatePattern('^(?:[A-Za-z0-9][A-Za-z0-9._-]{0,19})?$')][string]$TestTag
)
$ErrorActionPreference='Stop'
if($Version -cnotmatch '^\d+\.\d+\.\d+[a-z]?(?:[-+][A-Za-z0-9.-]+)?$') {throw 'Invalid shell build version.'}
if($ItemId -notmatch '^\d{6,12}$') {throw 'A Workshop item ID is required for the shell bridge.'}
$shell=Join-Path $DataDir 'Config/Shell'
New-Item -ItemType Directory -Path $shell -Force | Out-Null
# This fragment is inserted into the installed original by the local test
# launcher. The package contains only this owned addition, never the original.
$wrapper=@'
// VRV-owned addition inside ShellMain.
CreateControl("VrvBuildLabel", "STATIC") {
    Geometry("HCENTRE", "BOTTOM");
    Position(-172, -10);
    Size(125, 28);
    Style("TRANSPARENT", "INERT");
    CreateControl("Version", "STATIC") {
        Position(0, 0); Size(125, 13); Font("SMALL");
        Text("VRV BUILD_VERSION"); JustifyText("center"); Style("TRANSPARENT", "INERT");
    }
    TEST_CONTROL
}
'@
$testControl=if($TestTag) {
    'CreateControl("Test", "STATIC") { Position(0, 13); Size(125, 13); Font("SMALL"); Text("TEST '+$TestTag+'"); JustifyText("center"); Style("TRANSPARENT", "INERT"); }'
} else {''}
$caption="VRV $Version";if($TestTag) {$caption+=" TEST $TestTag"}
$wrapper=$wrapper.Replace('ITEM_ID',$ItemId).Replace('BUILD_VERSION',$Version).Replace('TEST_CONTROL',$testControl).Replace('BUILD_CAPTION',$caption)
[IO.File]::WriteAllText((Join-Path $shell 'vrv_shell_build_label.cfg'),$wrapper+"`r`n",[Text.Encoding]::ASCII)
[IO.File]::WriteAllText((Join-Path $DataDir 'Config/vrv_build.txt'),$caption+"`r`n",[Text.Encoding]::ASCII)
# VRV's own main menu shows the same caption above the game's version line.
$menuVars="// VRV: the build caption on the main screen (New-ShellBuildLabel.ps1).`r`nConfigureVarSys()`r`n{`r`n`tCreateString(`"vrv.build.caption`", `"$caption`");`r`n`tCreateString(`"vrv.ui.text`", `"`");`r`n}`r`n"
[IO.File]::WriteAllText((Join-Path $shell 'vrv_shell_build.cfg'),$menuVars,[Text.Encoding]::ASCII)
