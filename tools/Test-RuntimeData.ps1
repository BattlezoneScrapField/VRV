<# Executes native runtime transformations and compares semantic output with
   the existing installer generators, including refreshed dependency values. #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$CoreSource,[string]$FxSource)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-runtime-test-'+[guid]::NewGuid().ToString('N'))
$source=Join-Path $work 'source'; $recipes=Join-Path $work 'recipes'; $legacy=Join-Path $work 'legacy'
New-Item -ItemType Directory -Path $work,$source,$legacy | Out-Null
$latin1=[Text.Encoding]::GetEncoding(28591)
$script:checks=0
function Assert([bool]$ok,[string]$message) { $script:checks++; if(-not $ok) { throw $message } }
function Write-Fixture([string]$name,[string]$text) { [IO.File]::WriteAllBytes((Join-Path $source $name),$latin1.GetBytes($text)) }
function Odf([string]$path) {
    $result=@{}; $section=''
    foreach($line in [IO.File]::ReadAllLines($path,$latin1)) {
        if($line -match '^\s*\[([^\]]+)\]') { $section=$Matches[1].ToLowerInvariant(); continue }
        if($line -match '^\s*(\w+)\s*=\s*(.*)$') { $result[($section+'/'+$Matches[1].ToLowerInvariant())]=($Matches[2] -replace '\s*(//|;).*$', '').Trim() }
    }
    return $result
}
function Ui-Tokens([string]$path) {
    $text=[IO.File]::ReadAllText($path); $tokens=[Text.StringBuilder]::new(); $quoted=$false; $comment=$false
    for($i=0;$i -lt $text.Length;$i++) {
        $c=$text[$i]
        if($comment) { if($c -eq "`n") { $comment=$false }; continue }
        if($c -eq '"') { $quoted=-not $quoted }
        if(-not $quoted -and $c -eq '/' -and $i+1 -lt $text.Length -and $text[$i+1] -eq '/') { $comment=$true; $i++; continue }
        if($quoted -or -not [char]::IsWhiteSpace($c)) { [void]$tokens.Append($c) }
    }
    return $tokens.ToString()
}
try {
    $packed=Join-Path $work 'packed'; New-Item -ItemType Directory -Path $packed | Out-Null
    [IO.File]::WriteAllText((Join-Path $packed 'packed_tank.odf'),"[GameObjectClass]`r`nclassLabel=`"wingman`"`r`n[CraftClass]`r`ngoMsg=`"packed.wav`"`r`n",[Text.Encoding]::ASCII)
    Write-Fixture 'ivarchived_vsr.odf' "[GameObjectClass]`r`nclassLabel=`"packed_tank`"`r`n[CraftClass]`r`ncanHunt=0`r`n"
    Write-Fixture 'ivtank.odf' "// PRIVATE SOURCE SENTINEL`r`n[GameObjectClass]`r`nclassLabel=`"wingman`"`r`naiName=`"TankFriend`"`r`n[CraftClass]`r`ngoMsg=`"original.wav`"`r`nselectMsg=`"selected.wav`"`r`nhealth=100`r`n"
    Write-Fixture 'ivtank_vsr.odf' "[GameObjectClass]`r`nclassLabel=`"ivtank`"`r`n[CraftClass]`r`ncanHunt=0`r`ngoMsg=`"variant.wav`"`r`nuser1Msg=`"`"`r`n"
    Write-Fixture 'ivmbike.odf' "[GameObjectClass]`r`nclassLabel=`"wingman`"`r`n[CraftClass]`r`nattackTask=`"MortarBikeAttack`"`r`n"
    Write-Fixture 'ivmbike_vsr.odf' "[GameObjectClass]`r`nclassLabel=`"ivmbike`"`r`n[CraftClass]`r`nUseSelectWeapon=false`r`n"
    Write-Fixture 'projectile(not used).odf' "[GameObjectClass]`r`nclassLabel=`"bullet`"`r`n"
    foreach($pair in @(@('ivscav','scavenger'),@('ivturr','turrettank'),@('ivserv','serviceh'),@('ivscout','wingman'))) {
        Write-Fixture ($pair[0]+'.odf') ("[GameObjectClass]`r`nclassLabel=`""+$pair[1]+"`"`r`n[CraftClass]`r`nhealth=450`r`ngoMsg=`"`"`r`n")
    }
    # The APC trail must project identically through the legacy generator and
    # through the native policy.
    Write-Fixture 'ivapc.odf' "[GameObjectClass]`r`nclassLabel=`"apc`"`r`neffectHard1=`"hp_dust_1`"`r`neffectName1=`"emit_contrail2`"`r`neffectFlags1=2147483639`r`neffectHard2=`"hp_dust_2`"`r`neffectName2=`"emit_contrail2`"`r`neffectFlags2=2147483639`r`n[CraftClass]`r`n"
    Write-Fixture 'bzgame_keys.cfg' "// PRIVATE SOURCE SENTINEL`r`nBind(`"F1`",`"help`");`r`n"
    Write-Fixture 'bzgame_command.cfg' "// PRIVATE SOURCE SENTINEL`r`nCreateControl(`"CommandPanel`",`"WINDOW`")`r`n{`r`nOnEvent(`"PressCommand0`") { Cmd(`"control.command.item0.trigger`"); }`r`n}`r`n"
    $escape="// PRIVATE SOURCE SENTINEL`r`nExec(`"bzescape_play.cfg`");`r`nCreateControl(`"EscapePanel`",`"WINDOW`")`r`n{`r`n"
    foreach($event in @('Control::ActivateSelf','Control::DeactivateSelf','Play','Graphic','Sound','Load','Input','Game')) { $escape+="`tOnEvent(`"$event`")`r`n`t{`r`n`t`tCmd(`"original.event`");`r`n`t}`r`n" }
    $escape+="}`r`n"
    Write-Fixture 'bzescape.cfg' $escape; Write-Fixture 'bznopause.cfg' $escape
    & (Join-Path $repo 'tools/New-RuntimeData.ps1') -Source @($source) -OutDir $recipes
    foreach($file in Get-ChildItem -LiteralPath $recipes -File) {
        if($file.Extension -ne '.wav') { Assert (-not [IO.File]::ReadAllText($file.FullName).Contains('PRIVATE SOURCE SENTINEL')) ('Copied upstream source: '+$file.Name) }
    }
    Assert (@(Get-ChildItem -LiteralPath $recipes -Filter '*.vrvpatch').Count -eq 0) 'Dynamic bundle must not freeze the subject list.'
    Assert (@(Get-ChildItem -LiteralPath $recipes -Filter '*.odf').Count -eq 0) 'Commanders must be synthesized from current scouts.'
    Assert (-not(Test-Path (Join-Path $recipes 'ivtank.odf'))) 'Full patched ODF must remain local.'
    $vcvars=$env:VCVARS
    if(-not $vcvars) { $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'; $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath; $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat' }
    $exe=Join-Path $work 'runtime.exe'; $runner=Join-Path $work 'build.cmd'; $fixture=Join-Path $PSScriptRoot 'tests/RuntimeDataTests.cpp'; $shared=Join-Path $repo 'src/shared'
    $subjectIncludes="/I`"$shared`""
    if($CoreSource -or $FxSource) {
        $subjectRoot=Join-Path $work 'subject'
        New-Item -ItemType Directory -Path $subjectRoot | Out-Null
        if($CoreSource){Copy-Item -LiteralPath $CoreSource -Destination (Join-Path $subjectRoot 'RuntimeData.h')}
        if($FxSource){Copy-Item -LiteralPath $FxSource -Destination (Join-Path $subjectRoot 'RuntimeFx.h')}
        $subjectIncludes="/I`"$subjectRoot`" $subjectIncludes"
    }
    # SceneSaveAssets.h builds wreck meshes through MeshLod.cpp, whose writer
    # links meshoptimizer (the same pair the DLLs carry): one object each,
    # then the three are linked into the fixture.
    $compile="cl /nologo /EHsc /W4 /std:c++17 /MT /c $subjectIncludes /I`"$shared`""
    $objects=@(
        "$compile /Fo:`"$work\fixture.obj`" `"$fixture`"",
        "$compile /Fo:`"$work\meshlod.obj`" `"$shared\MeshLod.cpp`"",
        "$compile /Fo:`"$work\meshopt.obj`" `"$shared\MeshOptimizerUnit.cpp`"")
    $build="call `"$vcvars`" >nul || exit /b 1"
    foreach($line in $objects) { $build+="`r`n$line || exit /b 1" }
    $build+="`r`ncl /nologo /EHsc /MT /Fe:`"$exe`" `"$work\fixture.obj`" `"$work\meshlod.obj`" `"$work\meshopt.obj`"`r`n"
    [IO.File]::WriteAllText($runner,"@echo off`r`n$build",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) { throw 'Native runtime fixture did not compile.' }
    foreach($generation in 1..4) {
        if($generation -eq 2) {
            # Reuse exactly the same bundle after the installed source changes.
            $path=Join-Path $source 'ivtank.odf'; $text=[IO.File]::ReadAllText($path).Replace('original.wav','updated.wav').Replace('health=100','health=999')+"attackMsg=`"new-report.wav`"`r`n"
            [IO.File]::WriteAllBytes($path,$latin1.GetBytes($text))
        }
        if($generation -eq 3) {
            Write-Fixture 'evscout_new.odf' "[GameObjectClass]`r`nclassLabel=`"wingman`"`r`naiName=`"TankEnemy`"`r`n[CraftClass]`r`nhealth=876`r`ngoMsg=`"fresh.wav`"`r`n"
            Write-Fixture 'ivfresh.odf' "[GameObjectClass]`r`nclassLabel=`"ivtank`"`r`n[CraftClass]`r`ncanHunt=0`r`ngoMsg=`"fresh-variant.wav`"`r`n"
            # A removed unit must disappear; a class change needs a new profile.
            Remove-Item -LiteralPath (Join-Path $source 'ivturr.odf')
            Write-Fixture 'ivserv.odf' "[GameObjectClass]`r`nclassLabel=`"hover`"`r`n[CraftClass]`r`nhealth=450`r`n"
        }
        if($generation -eq 4) {
            Write-Fixture 'evcmdr_new.odf' "[GameObjectClass]`r`nclassLabel=`"evscout_new`"`r`nunitName=`"Dependency Commander`"`r`naiName=`"CommanderProcess`"`r`n[CraftClass]`r`ncanHunt=1`r`n"
            Write-Fixture 'ExtraUnit.ODF' "[GameObjectClass]`r`nclassLabel=`"turrettank`"`r`n[CraftClass]`r`nhealth=732`r`n"
        }
        $out=Join-Path $work "native-$generation"
        & $exe $source $recipes $out
        if($LASTEXITCODE) { throw 'Native runtime fixture failed.' }
        & (Join-Path $repo 'tools/New-AiOverrides.ps1') -Source @($source,$packed) -OutDir (Join-Path $legacy 'AI') | Out-Null
        & (Join-Path $repo 'tools/New-KeyBindings.ps1') -Source @($source) -OutDir (Join-Path $legacy 'UI') | Out-Null
        & (Join-Path $repo 'tools/New-EscapeMenu.ps1') -Source @($source) -OutDir (Join-Path $legacy 'UI') | Out-Null
        $expectedNames=@(Get-ChildItem -LiteralPath (Join-Path $legacy 'AI') -Filter '*.odf' -File | ForEach-Object {$_.Name.ToLowerInvariant()} | Sort-Object)
        $actualNames=@(Get-ChildItem -LiteralPath $out -Filter '*.odf' -File | ForEach-Object {$_.Name.ToLowerInvariant()} | Sort-Object)
        Assert (($expectedNames -join ',') -ceq ($actualNames -join ',')) 'Native current subject/Commander inventory differs.'
        foreach($name in $expectedNames) {
            $expected=Odf (Join-Path $legacy "AI/$name"); $actual=Odf (Join-Path $out $name)
            Assert ($expected.Count -eq $actual.Count) "$name section/key count differs."
            foreach($key in $expected.Keys) { Assert ($actual[$key] -eq $expected[$key]) "$name $key differs from existing generator." }
        }
        foreach($name in @('bzgame_keys.cfg','bzgame_command.cfg','bzescape.cfg','bznopause.cfg')) {
            $text=[IO.File]::ReadAllText((Join-Path $out $name))
            Assert ($text.Contains('PRIVATE SOURCE SENTINEL')) "$name must preserve source bytes."
            Assert ((Ui-Tokens (Join-Path $out $name)) -ceq (Ui-Tokens (Join-Path $legacy "UI/$name"))) "$name differs from legacy UI tokens."
        }
        Assert ([IO.File]::ReadAllText((Join-Path $out 'bzgame_command.cfg')).Contains('control.command.item0.trigger')) 'Native recycle dispatch lost.'
        Assert ([IO.File]::ReadAllText((Join-Path $out 'bzgame_command.cfg')).Contains('script.vrv.tactical.key7')) 'Defend command callback missing.'
        $projectedKeys=[IO.File]::ReadAllText((Join-Path $out 'bzgame_keys.cfg'))
        foreach($key in 0..9) {
            Assert (-not [regex]::IsMatch($projectedKeys,'Bind\("[^"\r\n]*\b'+$key+'"')) "Native runtime must preserve mode_select for squad member $key."
        }
    }
    Write-Host "PASS: $script:checks generator parity, source refresh and bundle ownership checks."
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-runtime-test-*') { throw 'Unexpected test cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
