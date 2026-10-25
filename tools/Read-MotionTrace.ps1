<# Summarizes a closed movement capture; measurements are signals, not a root-cause verdict. #>
[CmdletBinding()]
param([string]$LogPath,[switch]$AsJson)
$ErrorActionPreference='Stop'
$profiles=Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games/Battlezone Combat Commander'
if(-not $LogPath) {$LogPath=Join-Path $profiles 'VRV/VRV.log'}
$LogPath=(Resolve-Path -LiteralPath $LogPath).Path
if($LogPath.StartsWith([IO.Path]::GetFullPath($profiles).TrimEnd('\')+'\',[StringComparison]::OrdinalIgnoreCase) -and
    @(Get-Process battlezone2 -ErrorAction SilentlyContinue).Count) {throw 'Close the game before reading its active profile log.'}
$text=[IO.File]::ReadAllText($LogPath)
$starts=[regex]::Matches($text,'(?m)^MotionTrace start v=1[^\r\n]*')
if(-not $starts.Count) {throw 'No supported MotionTrace capture header was found.'}
$text=$text.Substring($starts[$starts.Count-1].Index)
$records=@(foreach($line in ($text -split '\r?\n')) {
    if($line -notmatch '^MotionTrace (\w+) ') {continue}
    $kind=$Matches[1];$row=@{record=$kind}
    foreach($match in [regex]::Matches($line,'(\w+)=([^\s]+)')) {$row[$match.Groups[1].Value]=$match.Groups[2].Value}
    [pscustomobject]$row
})
function Difference($Later,$Earlier) {
    if($null -eq $Later -or $null -eq $Earlier) {return $null}
    $delta=[long]$Later.tMs-[long]$Earlier.tMs
    if($delta -ge 0) {return $delta}
    return $null
}
function First($Rows,[string]$Stage) {return @($Rows | Where-Object {$_.record -eq 'request' -and $_.stage -eq $Stage} | Select-Object -First 1)[0]}
function Number([string]$Value) {return [double]::Parse($Value,[Globalization.CultureInfo]::InvariantCulture)}
$requests=@(foreach($group in @($records | Where-Object {$_.record -eq 'request' -and [long]$_.request -gt 0} | Group-Object request)) {
    $captured=First $group.Group 'captured';$begin=First $group.Group 'apply_begin';$applied=First $group.Group 'applied';$hunt=First $group.Group 'hunt_start'
    $order=@($records | Where-Object {$_.record -eq 'order' -and $_.request -eq $group.Name} | Sort-Object {[long]$_.tMs} | Select-Object -First 1)[0]
    [pscustomobject]@{Request=[long]$group.Name;Team=$captured.team;Mode=$captured.mode;FirstSequence=$captured.firstSeq;
        CapturedMs=$captured.tMs;QueueMs=(Difference $begin $captured);ApplyMs=(Difference $applied $begin);
        HuntStartAfterApplyMs=(Difference $hunt $begin);FirstOrderAfterApplyMs=(Difference $order $begin);
        CaptureToFirstOrderMs=(Difference $order $captured);Accepted=$applied.count}
})
$orders=@(foreach($group in @($records | Where-Object record -eq 'order' | Group-Object seq)) {
    $items=@($group.Group | Sort-Object {[long]$_.tMs});$span=[long]$items[-1].tMs-[long]$items[0].tMs
    $steps=@($items | ForEach-Object {Number $_.goalStep})
    [pscustomobject]@{Sequence=[int]$group.Name;Orders=$items.Count;FirstMs=[long]$items[0].tMs;LastMs=[long]$items[-1].tMs;
        ObservedRatePerSecond=$(if($span -gt 0) {($items.Count-1)*1000.0/$span} else {$null});
        MaxGoalStep=($steps | Measure-Object -Maximum).Maximum}
})
$timings=@(foreach($group in @($records | Where-Object record -eq 'timing' | Group-Object phase)) {
    [pscustomobject]@{Phase=$group.Name;Calls=($group.Group | ForEach-Object {[long]$_.calls} | Measure-Object -Sum).Sum;
        MaximumMs=(($group.Group | ForEach-Object {Number $_.maxUs} | Measure-Object -Maximum).Maximum/1000.0)}
})
$deltas=@($records | Where-Object record -eq 'world_delta');$switches=@($records | Where-Object record -eq 'display_delta')
$summary=[pscustomobject]@{
    Log=$LogPath;Capture=$starts[$starts.Count-1].Value;Requests=$requests;UnitOrders=$orders;PhaseTiming=$timings;
    WorldDeltaEvents=$deltas.Count;MaxPositionError=(@($deltas | ForEach-Object {Number $_.posError}) | Measure-Object -Maximum).Maximum;
    MaxGoalError=(@($deltas | ForEach-Object {Number $_.goalError}) | Measure-Object -Maximum).Maximum;
    DisplaySwitchEvents=$switches.Count;MaxDisplayError=(@($switches | ForEach-Object {Number $_.extrapolatedError}) | Measure-Object -Maximum).Maximum;
    UiGapEvents=@($records | Where-Object record -eq 'ui_gap').Count;
    Dropped=(@($records | Where-Object record -eq 'summary' | ForEach-Object {[long]$_.dropped}) | Measure-Object -Sum).Sum;
    Limited='Latest capture only; bounded/rate-limited samples; missing stages remain unknown; UI timer is not a frame-time measurement. Phase times overlap.'
}
if($AsJson) {$summary | ConvertTo-Json -Depth 6} else {$summary}
