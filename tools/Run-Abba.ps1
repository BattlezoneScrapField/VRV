# Wave III (T-1115) + SAIHANDOFF XV P0-04: strict-identity serial ABBA campaign runner.
#
# Every run goes through Measure-Map-Perf.ps1 (fresh probe profile, arm DLLs
# copied into the package and hash-checked, strict mission provenance decision)
# and carries immutable campaign, block, run and pair identities. The order per
# map in a block is A B B A, then B A A B for the next block, so drift and
# warm-cache effects fall on both arms equally.
#
# P0-04: one unique output directory per campaign. The immutable campaign plan
# lives inside it; every launch gets a start receipt before the probe starts
# and a result receipt with the probe's actual exit code afterwards. The child
# probe exit status is checked, not just PowerShell exceptions. Summarize-Perf
# reconciles the plan against the receipts and run directories and refuses
# results from another or an older campaign.
#
# -Adaptive re-runs Summarize-Perf.py against THIS campaign directory after
# every block and stops only when every map has at least -MinPairs qualified
# pairs (default 6) AND the 95 % confidence-interval half width of the mean-FPS
# pair delta is at most -TargetHalfWidthPercent; otherwise it runs blocks up to
# -MaxBlocks. Stopping (settled or max blocks) writes adaptive-termination.json
# with the completed block count.
# -Control builds a baseline-vs-baseline A/A control (default labels AA1/AA2).
[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$ArmA,
    [Parameter(Mandatory)][string]$ArmB,
    [string]$LabelA='BASE',
    [string]$LabelB='CAND',
    [Parameter(Mandatory)][string[]]$Maps,
    [ValidateRange(1,8)][int]$Blocks=3,
    [ValidateRange(60,1800)][int]$Seconds=150,
    [string]$OutputRoot,
    [switch]$Adaptive,
    [ValidateRange(1,20)][int]$MinPairs=6,
    [ValidateRange(0.1,100)][double]$TargetHalfWidthPercent=5.0,
    [ValidateRange(1,8)][int]$MaxBlocks=6,
    [switch]$Control,
    # Maps absent from the PLAY NOW catalogue (chilli.bzn) launch directly
    # from the command line instead; the loaded map is still verified.
    [string[]]$DirectMapMaps=@(),
    [string]$Seed='0',
    [string]$Workload,
    # Optional operator gate: before each launch the runner waits until this
    # file exists, then consumes it. This lets an unattended driver inspect
    # receipts or run commands only while no game is running (focus hygiene).
    [string]$GateFile
)
$ErrorActionPreference='Stop'
. (Join-Path $PSScriptRoot 'VrvPerfIdentity.ps1')
$probe=Join-Path $PSScriptRoot 'Measure-Map-Perf.ps1'
$summarizer=Join-Path $PSScriptRoot 'Summarize-Perf.py'
$repo=Split-Path $PSScriptRoot -Parent
$utf8NoBom=[Text.UTF8Encoding]::new($false)

function Write-JsonNew([string]$Path,$Object) {
    $bytes=$utf8NoBom.GetBytes(($Object | ConvertTo-Json -Depth 12))
    try {
        $stream=[IO.File]::Open($Path,[IO.FileMode]::CreateNew,[IO.FileAccess]::Write,[IO.FileShare]::Read)
    } catch [IO.IOException] {
        throw "Refusing to overwrite immutable receipt $Path"
    }
    try { $stream.Write($bytes,0,$bytes.Length) } finally { $stream.Dispose() }
}

function Write-AttemptReceipt([string]$AttemptsDir,[string]$Kind,[string]$RunId,[int]$Attempt,$Object) {
    $path=Join-Path $AttemptsDir ("$RunId.attempt-$Attempt.$Kind.json")
    Write-JsonNew $path $Object
    return $path
}

# pwsh -File passes "a.bzn,b.bzn" as one string.
$Maps=@($Maps | ForEach-Object { $_ -split ',' } | ForEach-Object { $_.Trim() } | Where-Object { $_ })
$DirectMapMaps=@($DirectMapMaps | ForEach-Object { $_ -split ',' } | ForEach-Object { $_.Trim() } | Where-Object { $_ })
if(!$OutputRoot){$OutputRoot=Join-Path $repo 'build/performance/perf'}
New-Item -ItemType Directory -Force -Path $OutputRoot | Out-Null
if($Adaptive){
    $neededBlocks=[math]::Max($Blocks,[math]::Ceiling($MinPairs/2.0))
    if($neededBlocks -gt $Blocks){$Blocks=[int]$neededBlocks}
    if($MaxBlocks -lt $Blocks){$MaxBlocks=$Blocks}
}
if(!$Workload){$Workload=('abba-default-{0}s' -f $Seconds)}
$limit=if($Adaptive){$MaxBlocks}else{$Blocks}
$stamp=(Get-Date).ToUniversalTime().ToString('yyyyMMddTHHmmssZ')
$short=[guid]::NewGuid().ToString('N').Substring(0,8)
$campaignId="campaign-$stamp-$short"
# P0-04: a unique output directory per campaign; no shared OutputRoot results.
$campaignDir=Join-Path $OutputRoot $campaignId
New-Item -ItemType Directory -Force -Path $campaignDir | Out-Null
$attemptsDir=Join-Path $campaignDir 'attempts'
New-Item -ItemType Directory -Force -Path $attemptsDir | Out-Null
$log=Join-Path $campaignDir ("abba-$stamp-$short.log")

# Exact baseline and candidate manifests are fixed before any run starts.
$armManifestA=Get-VrvArmManifest -ArmDir $ArmA -Label $LabelA
$armManifestB=Get-VrvArmManifest -ArmDir $ArmB -Label $LabelB
$armManifestShaA=Get-VrvManifestSha256 $armManifestA
$armManifestShaB=Get-VrvManifestSha256 $armManifestB
$armAJoined=(($armManifestA.arm.Keys | Sort-Object | ForEach-Object { $armManifestA.arm[$_] }) -join '|')
$armBJoined=(($armManifestB.arm.Keys | Sort-Object | ForEach-Object { $armManifestB.arm[$_] }) -join '|')
$sameArm=$armAJoined -eq $armBJoined
$isControl=[bool]$Control -or $sameArm
if($Control -and -not $PSBoundParameters.ContainsKey('LabelA') -and -not $PSBoundParameters.ContainsKey('LabelB')){
    $LabelA='AA1';$LabelB='AA2'
    $armManifestA=Get-VrvArmManifest -ArmDir $ArmA -Label $LabelA
    $armManifestB=Get-VrvArmManifest -ArmDir $ArmB -Label $LabelB
    $armManifestShaA=Get-VrvManifestSha256 $armManifestA
    $armManifestShaB=Get-VrvManifestSha256 $armManifestB
}

# Immutable campaign plan: block, pair and run identities for every planned
# launch (including blocks an adaptive run may never reach).
$plannedBlocks=@()
$plannedRuns=@()
for($b=0;$b -lt $limit;$b++){
    $blockOrdinal=$b+1
    $blockId="block-$blockOrdinal"
    $order=if($b%2 -eq 0){@('A','B','B','A')}else{@('B','A','A','B')}
    $pairs=@()
    foreach($map in $Maps){
        $mapLeaf=([IO.Path]::GetFileNameWithoutExtension($map) -replace '[^A-Za-z0-9_-]','_')
        for($p=0;$p -lt 2;$p++){
            $pairOrdinal=$p+1
            $pairId="pair-$short-b$blockOrdinal-$mapLeaf-p$pairOrdinal"
            $pairRuns=@()
            for($pos=1;$pos -le 2;$pos++){
                $arm=$order[$p*2+$pos-1]
                $roleLabel=if($arm -eq 'A'){$LabelA}else{$LabelB}
                $runId="run-$short-b$blockOrdinal-$mapLeaf-p$pairOrdinal-$pos-$arm"
                $mapLeafPlain=[IO.Path]::GetFileNameWithoutExtension($map)
                $directMap=[bool](@($DirectMapMaps | Where-Object { $_ -ieq $map -or $_ -ieq $mapLeafPlain }).Count)
                $entry=[ordered]@{
                    campaignId=$campaignId; blockId=$blockId; blockOrdinal=$blockOrdinal;
                    map=$map; mapLeaf=$mapLeaf; pairId=$pairId; pairOrdinal=$pairOrdinal;
                    pairPosition=$pos; armRole=$arm; label=$roleLabel; runId=$runId;
                    directMap=$directMap
                }
                $pairRuns+=$entry
                $plannedRuns+=$entry
            }
            $pairs+=[ordered]@{pairId=$pairId; pairOrdinal=$pairOrdinal; runs=$pairRuns}
        }
    }
    $plannedBlocks+=[ordered]@{blockId=$blockId; blockOrdinal=$blockOrdinal; order=$order; pairs=$pairs}
}
$probeSha=Get-VrvFileSha256 $probe
$summarizerSha=Get-VrvFileSha256 $summarizer
$campaignFile=Join-Path $campaignDir ("campaign-$stamp-$short.json")
$campaignManifest=[ordered]@{
    campaignId=$campaignId; createdUtc=(Get-Date).ToUniversalTime().ToString('o');
    outputRoot=$campaignDir; labelA=$LabelA; labelB=$LabelB; armA=$armManifestA; armB=$armManifestB;
    armAManifestSha256=$armManifestShaA; armBManifestSha256=$armManifestShaB;
    control=$isControl; maps=$Maps; seconds=$Seconds; seed=$Seed; workload=$Workload;
    blocks=$limit; adaptive=[bool]$Adaptive; minPairs=$MinPairs;
    targetHalfWidthPercent=$TargetHalfWidthPercent; maxBlocks=$MaxBlocks;
    probeSha256=$probeSha; summarizerSha256=$summarizerSha;
    plannedBlocks=$plannedBlocks; plannedRuns=$plannedRuns
}
Write-JsonNew $campaignFile $campaignManifest
$planSha=Get-VrvFileSha256 $campaignFile
"[$((Get-Date).ToUniversalTime().ToString('s')+'Z')] campaign $campaignId manifest $campaignFile plan $planSha" | Tee-Object -FilePath $log -Append

$i=0
$total=$plannedRuns.Count
$block=0
$adaptiveSettled=$false
$adaptiveStopped=$false
while($block -lt $limit){
    $blockOrdinal=$block+1
    $blockPlan=$plannedBlocks[$block]
    $blockRuns=@($plannedRuns | Where-Object { $_.blockOrdinal -eq $blockOrdinal })
    foreach($entry in $blockRuns){
        ++$i
        $dir=if($entry.armRole -eq 'A'){$ArmA}else{$ArmB}
        $expectedManifestSha=if($entry.armRole -eq 'A'){$armManifestShaA}else{$armManifestShaB}
        $expectedArmManifest=if($entry.armRole -eq 'A'){$armManifestA}else{$armManifestB}
        "[$((Get-Date).ToUniversalTime().ToString('s')+'Z')] block $blockOrdinal step $i/$total $($entry.map) $($entry.label) pair $($entry.pairId) pos $($entry.pairPosition) role $($entry.armRole)" | Tee-Object -FilePath $log -Append
        if($GateFile){
            "[$((Get-Date).ToUniversalTime().ToString('s')+'Z')] gate waiting for $GateFile" | Tee-Object -FilePath $log -Append
            while(!(Test-Path -LiteralPath $GateFile)){Start-Sleep -Milliseconds 500}
            Remove-Item -LiteralPath $GateFile -Force
            "[$((Get-Date).ToUniversalTime().ToString('s')+'Z')] gate released $($entry.runId)" | Tee-Object -FilePath $log -Append
        }
        # Exact arm identity is re-verified before every launch; a mutated arm
        # directory is never silently measured under the original plan.
        $activeManifest=$null
        try {
            $activeManifest=Get-VrvArmManifest -ArmDir $dir -Label $entry.label
            $activeSha=Get-VrvManifestSha256 $activeManifest
            if($activeSha -ne $expectedManifestSha){
                throw "Arm identity changed: expected $expectedManifestSha, found $activeSha"
            }
        } catch {
            $armError=$_.Exception.Message
            "FAILED: arm identity check: $armError" | Tee-Object -FilePath $log -Append
            $attempt=1
            while(Test-Path -LiteralPath (Join-Path $attemptsDir ("$($entry.runId).attempt-$attempt.start.json"))){$attempt++}
            $startedUtc=(Get-Date).ToUniversalTime().ToString('o')
            Write-AttemptReceipt $attemptsDir 'start' $entry.runId $attempt ([ordered]@{
                campaignId=$campaignId; planSha256=$planSha; runId=$entry.runId; attempt=$attempt;
                blockId=$entry.blockId; blockOrdinal=$entry.blockOrdinal; pairId=$entry.pairId;
                pairPosition=$entry.pairPosition; armRole=$entry.armRole; label=$entry.label;
                map=$entry.map; startedUtc=$startedUtc; armDir=$dir; outcome='ARM_IDENTITY_MISMATCH'
            }) | Out-Null
            Write-AttemptReceipt $attemptsDir 'result' $entry.runId $attempt ([ordered]@{
                campaignId=$campaignId; planSha256=$planSha; runId=$entry.runId; attempt=$attempt;
                blockId=$entry.blockId; blockOrdinal=$entry.blockOrdinal; pairId=$entry.pairId;
                pairPosition=$entry.pairPosition; armRole=$entry.armRole; label=$entry.label;
                map=$entry.map; finishedUtc=(Get-Date).ToUniversalTime().ToString('o');
                probeExit=-1; outcome='ARM_IDENTITY_MISMATCH'; error=$armError
            }) | Out-Null
            continue
        }
        $attempt=1
        while(Test-Path -LiteralPath (Join-Path $attemptsDir ("$($entry.runId).attempt-$attempt.start.json"))){$attempt++}
        $startedUtc=(Get-Date).ToUniversalTime().ToString('o')
        $startReceipt=[ordered]@{
            campaignId=$campaignId; planSha256=$planSha; runId=$entry.runId; attempt=$attempt;
            blockId=$entry.blockId; blockOrdinal=$entry.blockOrdinal; pairId=$entry.pairId;
            pairPosition=$entry.pairPosition; armRole=$entry.armRole; label=$entry.label;
            map=$entry.map; startedUtc=$startedUtc; armDir=$dir;
            armManifestSha256=$expectedManifestSha; probe=$probe
        }
        Write-AttemptReceipt $attemptsDir 'start' $entry.runId $attempt $startReceipt | Out-Null
        $probeExit=-1
        $probeError=$null
        $probeOutput=@()
        try {
            $probeArgs=@(
                '-NoProfile','-File',$probe,'-Map',$entry.map,'-Mode','Default','-Seconds',$Seconds,
                '-Label',$entry.label,'-ArmDir',$dir,'-OutputRoot',$campaignDir,
                '-CampaignId',$campaignId,'-BlockId',$entry.blockId,'-BlockOrdinal',$entry.blockOrdinal,
                '-RunId',$entry.runId,'-PairId',$entry.pairId,'-PairPosition',$entry.pairPosition,
                '-ArmRole',$entry.armRole,'-ArmADir',$ArmA,'-ArmBDir',$ArmB,
                '-LabelA',$LabelA,'-LabelB',$LabelB,'-Seed',$Seed,'-Workload',$Workload
            )
            if($isControl){$probeArgs+='-Control'}
            if($entry.directMap){$probeArgs+='-DirectMap'}
            $probeOutput=@(& pwsh @probeArgs 2>&1)
            $probeExit=$LASTEXITCODE
        } catch {
            $probeError=$_.Exception.Message
            $probeExit=-1
        }
        $probeOutput | Select-Object -Last 3 | Tee-Object -FilePath $log -Append
        if($probeExit -ne 0){
            $detail=if($probeError){" exception: $probeError"}else{''}
            "FAILED: probe exit $probeExit$detail" | Tee-Object -FilePath $log -Append
        }
        $resultReceipt=[ordered]@{
            campaignId=$campaignId; planSha256=$planSha; runId=$entry.runId; attempt=$attempt;
            blockId=$entry.blockId; blockOrdinal=$entry.blockOrdinal; pairId=$entry.pairId;
            pairPosition=$entry.pairPosition; armRole=$entry.armRole; label=$entry.label;
            map=$entry.map; finishedUtc=(Get-Date).ToUniversalTime().ToString('o');
            probeExit=$probeExit; outcome=$(if($probeExit -eq 0){'OK'}else{'FAILED'})
        }
        if($probeError){$resultReceipt.error=$probeError}
        Write-AttemptReceipt $attemptsDir 'result' $entry.runId $attempt $resultReceipt | Out-Null
    }
    $block++
    if(!$Adaptive){ if($block -ge $limit){break} }
    else {
        # Stop only after at least $Blocks blocks and only when every map has
        # -MinPairs qualified pairs and the FPS delta 95 % CI half width is
        # within -TargetHalfWidthPercent. Uncertainty, not a 2-pair sample
        # stdev, is the stopping condition. The adaptive report is computed
        # on THIS campaign directory only.
        if($block -lt $Blocks -or $block -ge $limit){ continue }
        $controlled=$null
        $controlledFile=Join-Path $campaignDir 'controlled-comparison.json'
        try {
            if(Test-Path -LiteralPath $controlledFile){Remove-Item -LiteralPath $controlledFile -Force}
            $summaryStart=Get-Date
            $null=& python -I $summarizer $campaignDir '--pairs' '--min-pairs' "$MinPairs" 2>&1
            $summaryExit=$LASTEXITCODE
            if($summaryExit -ne 0){
                "adaptive summary failed: exit $summaryExit" | Tee-Object -FilePath $log -Append
            } elseif(!(Test-Path -LiteralPath $controlledFile)){
                "adaptive summary failed: no fresh controlled receipt" | Tee-Object -FilePath $log -Append
            } elseif((Get-Item -LiteralPath $controlledFile).LastWriteTime -lt $summaryStart.AddSeconds(-1)){
                "adaptive summary failed: controlled receipt is stale" | Tee-Object -FilePath $log -Append
            } else {
                $controlled=Get-Content -LiteralPath $controlledFile -Raw | ConvertFrom-Json
                $foreign=@($controlled.scenarios | Where-Object { $_.campaign_id -ne $campaignId })
                if($foreign.Count){
                    "adaptive summary failed: foreign campaign report" | Tee-Object -FilePath $log -Append
                    $controlled=$null
                }
            }
        } catch { "adaptive summary failed: $($_.Exception.Message)" | Tee-Object -FilePath $log -Append }
        if($null -eq $controlled){
            "[adaptive] no controlled summary available - continuing (block $($block+1), max $limit)" | Tee-Object -FilePath $log -Append
            continue
        }
        $settled=$true
        foreach($m in $Maps){
            $scenarios=@($controlled.scenarios | Where-Object {
                $_.map -ieq $m -and ($_.campaign_id -eq $campaignId) -and ([bool]$_.control -eq $isControl)
            })
            if(!$scenarios.Count){
                $settled=$false
                "[adaptive] ${m}: 0 qualified scenarios for $campaignId - more blocks needed" | Tee-Object -FilePath $log -Append
                continue
            }
            foreach($sc in $scenarios){
                $pairs=[int]$sc.qualified_pairs
                $fps=$sc.metrics.mean_fps
                $half=$null
                if($null -ne $fps -and $null -ne $fps.ci95_half_width_pct){$half=[double]$fps.ci95_half_width_pct}
                $mean=$null
                if($null -ne $fps -and $null -ne $fps.relative_mean_pct){$mean=[double]$fps.relative_mean_pct}
                "[adaptive] ${m}: pairs $pairs/$MinPairs, FPS mean delta $mean %, CI95 half-width $half % (target <= $TargetHalfWidthPercent %)" | Tee-Object -FilePath $log -Append
                if($pairs -lt $MinPairs -or $null -eq $half -or $half -gt $TargetHalfWidthPercent){$settled=$false}
            }
        }
        if($settled){
            $adaptiveSettled=$true
            $adaptiveStopped=$true
            "[adaptive] settled after block $block" | Tee-Object -FilePath $log -Append
            $termination=[ordered]@{
                campaignId=$campaignId; planSha256=$planSha;
                completedBlocks=$block; settled=$true; reason='settled: every map met MinPairs and CI95 half-width target';
                minPairs=$MinPairs; targetHalfWidthPercent=$TargetHalfWidthPercent;
                timestamp=(Get-Date).ToUniversalTime().ToString('o')
            }
            Write-JsonNew (Join-Path $campaignDir 'adaptive-termination.json') $termination
            break
        }
        "[adaptive] continuing to block $($block+1) (max $limit)" | Tee-Object -FilePath $log -Append
    }
}
if($Adaptive -and -not $adaptiveStopped){
    $settled=$adaptiveSettled
    $reason=if($settled){'settled'}else{'max blocks reached without meeting adaptive criteria'}
    $termination=[ordered]@{
        campaignId=$campaignId; planSha256=$planSha;
        completedBlocks=$block; settled=$settled; reason=$reason;
        minPairs=$MinPairs; targetHalfWidthPercent=$TargetHalfWidthPercent;
        timestamp=(Get-Date).ToUniversalTime().ToString('o')
    }
    $termPath=Join-Path $campaignDir 'adaptive-termination.json'
    if(!(Test-Path -LiteralPath $termPath)){
        Write-JsonNew $termPath $termination
    }
}
"done $i runs in $block block(s); campaign $campaignId; manifest $campaignFile" | Tee-Object -FilePath $log -Append
