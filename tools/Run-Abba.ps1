# T-1112 (VRV-817), promoted to tools for T-1114 Wave I (P0-03): serial ABBA
# runs of two arms on one or more maps. Every run goes through
# Measure-Map-Perf.ps1 (fresh probe profile, arm DLLs copied into the package
# and hash-checked, strict mission provenance decision).
# The order per map is A B B A, then B A A B for the next block, so drift and
# warm-cache effects fall on both arms equally. Failed, incomplete or
# protocol-rejected runs stay in perf/ and in the summary; nothing is dropped.
# The probe stops only the game it started itself; this runner never kills a
# game it did not start.
#
# Wave III (T-1114) adaptive repetition: with -Adaptive the runner re-reads the
# paired FPS deltas after every finished block (Summarize-Perf.py --pairs) and
# stops early once every map has at least 2 complete, protocol-qualified pairs
# whose FPS-delta sample stdev is <= TargetSpreadPercent; otherwise it runs up
# to MaxBlocks blocks (>= Blocks). No gain is declared from one favorable run.
[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$ArmA,
    [Parameter(Mandatory)][string]$ArmB,
    [string]$LabelA='BASE',
    [string]$LabelB='CAND',
    [Parameter(Mandatory)][string[]]$Maps,
    [ValidateRange(1,8)][int]$Blocks=1,
    [ValidateRange(60,1800)][int]$Seconds=150,
    [string]$OutputRoot,
    [switch]$Adaptive,
    [double]$TargetSpreadPercent=10,
    [ValidateRange(1,8)][int]$MaxBlocks=4
)
$ErrorActionPreference='Stop'
$probe=Join-Path $PSScriptRoot 'Measure-Map-Perf.ps1'
$summarizer=Join-Path $PSScriptRoot 'Summarize-Perf.py'
$repo=Split-Path $PSScriptRoot -Parent
# pwsh -File passes "a.bzn,b.bzn" as one string.
$Maps=@($Maps | ForEach-Object { $_ -split ',' } | ForEach-Object { $_.Trim() } | Where-Object { $_ })
if(!$OutputRoot){$OutputRoot=Join-Path $repo 'build/performance/perf'}
if($Adaptive -and $Blocks -lt 1){$Blocks=1}
if($Adaptive -and $MaxBlocks -lt $Blocks){$MaxBlocks=$Blocks}
$log=Join-Path $OutputRoot ('abba-'+(Get-Date).ToUniversalTime().ToString('yyyyMMddTHHmmss')+'Z.log')
New-Item -ItemType Directory -Force -Path $OutputRoot | Out-Null
$i=0
$total=$Blocks*$Maps.Count*4
$limit=if($Adaptive){$MaxBlocks}else{$Blocks}
$block=0
while($block -lt $limit){
    $order=if($block%2 -eq 0){@('A','B','B','A')}else{@('B','A','A','B')}
    foreach($map in $Maps){
        foreach($arm in $order){
            ++$i
            $dir=if($arm -eq 'A'){$ArmA}else{$ArmB}
            $label=if($arm -eq 'A'){$LabelA}else{$LabelB}
            "[$((Get-Date).ToUniversalTime().ToString('s')+'Z')] block $($block+1) step $i/$total $map $label" | Tee-Object -FilePath $log -Append
            try {
                & pwsh -NoProfile -File $probe -Map $map -Mode Default -Seconds $Seconds -Label $label -ArmDir $dir -OutputRoot $OutputRoot *>&1 |
                    Select-Object -Last 3 | Tee-Object -FilePath $log -Append
            } catch {
                "FAILED: $($_.Exception.Message)" | Tee-Object -FilePath $log -Append
            }
        }
    }
    $block++
    if(!$Adaptive){ if($block -ge $limit){break} }
    else {
        # Wave III: stop when every map has >= 2 pairs and the FPS-delta sample
        # stdev is <= TargetSpreadPercent; otherwise run another block.
        if($block -lt $Blocks -or $block -ge $limit){ continue }
        $runs=@()
        try {
            $runs=@(& python -I $summarizer $OutputRoot --pairs 2>&1 | ForEach-Object { "$_" })
        } catch { "adaptive summary failed: $($_.Exception.Message)" | Tee-Object -FilePath $log -Append }
        $deltas=@{}
        foreach($line in $runs){
            if($line -match '^pair (\S+): .*?\bFPS ([+-]?[0-9.]+) %'){
                $m=$Matches[1]; $v=[double]$Matches[2]
                if(!$deltas.ContainsKey($m)){$deltas[$m]=[System.Collections.Generic.List[double]]::new()}
                $deltas[$m].Add($v)
            }
        }
        $settled=$true
        foreach($m in $Maps){
            $ds=if($deltas.ContainsKey($m)){$deltas[$m]}else{@()}
            if($ds.Count -lt 2){$settled=$false; "[adaptive] ${m}: $($ds.Count) pair(s) - more blocks needed" | Tee-Object -FilePath $log -Append; continue}
            $mean=($ds | Measure-Object -Average).Average
            $sum=($ds | ForEach-Object { ($_-$mean)*($_-$mean) } | Measure-Object -Sum).Sum
            $sd=[math]::Sqrt($sum/[math]::Max(1,$ds.Count-1))
            "[adaptive] ${m}: pairs $($ds.Count), delta stdev $([math]::Round($sd,2)) % (target <= $TargetSpreadPercent %)" | Tee-Object -FilePath $log -Append
            if($sd -gt $TargetSpreadPercent){$settled=$false}
        }
        if($settled){ "[adaptive] settled after block $block" | Tee-Object -FilePath $log -Append; break }
        "[adaptive] continuing to block $($block+1) (max $limit)" | Tee-Object -FilePath $log -Append
    }
}
"done $i runs in $block block(s)" | Tee-Object -FilePath $log -Append
