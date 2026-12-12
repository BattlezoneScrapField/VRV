<# T-1087: a row of the constructor's build list that cannot be ordered is grey,
   as in the stock command panel, and carries no "(locked)" text. Checks the
   engine bytes EngineRowState.h relies on against the recorded exe, the rows of
   vrv_rigbuild.cfg, and that the fixed texts fit a row. #>
[CmdletBinding()]
param()
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$state=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/EngineRowState.h'))
$orders=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/UnitOrders.cpp'))
$cfg=[IO.File]::ReadAllText((Join-Path $repo 'mod/Data/Config/Escape/vrv_rigbuild.cfg'))
function Assert($ok,[string]$what){if(-not $ok){throw "FAIL: $what"};$script:checks++}
$checks=0

$from=$orders.IndexOf('void UnitOrders::UpdateRigMenu(int TPS)');$to=$orders.IndexOf('bool UnitOrders::TransferDrivable(',[Math]::Max($from,0))
Assert ($from -ge 0 -and $to -gt $from) 'UpdateRigMenu found'
$menu=$orders.Substring($from,$to-$from)
Assert ($menu -notmatch '\(locked\)|\(too far\)') 'no "(locked)" or "(too far)" text in a row'
Assert ($menu -match 'rowstate::Set\(row, !o\.listed \|\| o\.unlocked\)') 'a locked item is grey'
Assert ($menu -match 'IFace_IsActive\(row\) != o\.listed') 'a slot without an item has no row'
foreach($row in 'Repair','Upgrade','Demolish'){Assert ($menu -match "rowstate::Set\(""VrvRigBuild\.$row"",") "row $row turns grey when there is nothing to do"}

# The rows the code names exist, built like the command panel's.
$rows=@(1..9|ForEach-Object{"Item$_"})+'Item0','Repair','Upgrade','Demolish'
foreach($row in $rows){
    $at=$cfg.IndexOf("CreateControl(""$row"", ""STATIC"")");Assert ($at -ge 0) "row $row in the panel"
    $next=$cfg.IndexOf('Style("TRANSPARENT", "INERT");',$at);$end=$cfg.IndexOf("`tCreateControl(""",$cfg.IndexOf('CommandPanelItemCost',$next))
    $block=if($end -gt 0){$cfg.Substring($at,$end-$at)}else{$cfg.Substring($at)}
    foreach($part in @(('Key','CommandPanelKey'),('Item','CommandPanelItem'),('BG1','CommandPanelItemBG1'),('BG2','CommandPanelItemBG2'),('Text','CommandPanelItemText'),('Cost','CommandPanelItemCost'))){
        Assert ($block.Contains("CreateControl(""$($part[0])"", ""$($part[1])"")")) "row $row has $($part[0])"
    }
}
# 112 px of the small font hold about 26 characters (owner's picture, 12.12.2026).
foreach($m in [regex]::Matches($menu,'strcpy_s\((?:line|text), (?:standing \? )?"([^"]+)"(?: : "([^"]+)")?\)')){
    foreach($g in 1,2){if($m.Groups[$g].Success){Assert ($m.Groups[$g].Value.Length -le 26) "fits a row: $($m.Groups[$g].Value)"}}
}

# The engine bytes, against the recorded public 2.0.185.
$exe=Join-Path (Split-Path $repo -Parent) '.freebuff/public-port-185/public-2.0.185-live.exe'
$sites=[regex]::Matches($state,'\{(0x[0-9a-f]+),\{([0-9a-fx,]+)\},(\d+)\}')
Assert ($sites.Count -eq 3) 'three engine sites'
if(Test-Path -LiteralPath $exe){
    $image=[IO.File]::ReadAllBytes($exe)
    $pe=[BitConverter]::ToInt32($image,0x3c);$table=$pe+24+[BitConverter]::ToUInt16($image,$pe+20)
    $va=[BitConverter]::ToUInt32($image,$table+12);$raw=[BitConverter]::ToUInt32($image,$table+20)
    foreach($site in $sites){
        $bytes=@($site.Groups[2].Value.Split(',')|ForEach-Object{[Convert]::ToByte($_,16)})
        Assert ($bytes.Count -eq [int]$site.Groups[3].Value) "size of site $($site.Groups[1].Value)"
        $offset=[Convert]::ToInt32($site.Groups[1].Value,16)-$va+$raw
        for($i=0;$i -lt $bytes.Count;++$i){Assert ($image[$offset+$i] -eq $bytes[$i]) "byte $i of site $($site.Groups[1].Value)"}
    }
    $native='engine bytes checked'
}else{$native='recorded exe absent, engine bytes not checked'}
Write-Output "PASS: rig panel rows ($checks checks; $native)."
