<# Wave III identity checks: PowerShell and Python canonical manifest hashing
# agree, an arm manifest changes with any DLL hash, and Run-Abba/Measure-Map-Perf
# carry the campaign/block/run/pair identity fields.
#>
$ErrorActionPreference='Stop'
$tools=Split-Path $PSScriptRoot -Parent
. (Join-Path $tools 'VrvPerfIdentity.ps1')
$checks=0
function Check([string]$name,[bool]$ok){$script:checks++;if(!$ok){Write-Host "FAIL: $name";exit 1}}
$manifest=[ordered]@{
    label='BASE'
    arm=[ordered]@{'Strategy02.dll'=('a'*64);'Instant.dll'=('b'*64);'VrvPrepare.dll'=('c'*64);
        'mpinstant.dll'=('d'*64);'StratCTF.dll'=('e'*64);'deathmatch01.dll'=('f'*64)}
    buildManifestSha256=('1'*64)
}
$psHash=Get-VrvManifestSha256 $manifest
# Compute with Python itself so the test cannot drift from the summarizer.
$pyFile=Join-Path ([IO.Path]::GetTempPath()) ('vrv-perf-identity-'+[guid]::NewGuid().ToString('N')+'.py')
$pyCode=@'
import hashlib, json, sys
with open(sys.argv[1], encoding="utf-8-sig") as stream:
    obj=json.load(stream)
lines=["label="+str(obj.get("label","")),"buildManifestSha256="+str(obj.get("buildManifestSha256",""))]
for key in sorted(obj["arm"], key=str.lower):
    lines.append(key.lower()+"="+str(obj["arm"][key]).upper())
print(hashlib.sha256("\n".join(lines).encode("utf-8")).hexdigest().upper())
'@
[IO.File]::WriteAllText($pyFile,$pyCode,[Text.UTF8Encoding]::new($false))
$json=($manifest | ConvertTo-Json -Compress -Depth 5)
$jsonFile=Join-Path ([IO.Path]::GetTempPath()) ('vrv-perf-identity-'+[guid]::NewGuid().ToString('N')+'.json')
[IO.File]::WriteAllText($jsonFile,$json,[Text.UTF8Encoding]::new($false))
try {
    $pyHash=(& python -I $pyFile $jsonFile).Trim()
} finally {
    Remove-Item -LiteralPath $pyFile -Force -ErrorAction SilentlyContinue
    Remove-Item -LiteralPath $jsonFile -Force -ErrorAction SilentlyContinue
}
Check 'PowerShell and Python canonical arm manifest hash agree' ($psHash -eq $pyHash)
$changed=$json | ConvertFrom-Json
$changed.arm.'Strategy02.dll'=('0'*64)
$changedJson=($changed | ConvertTo-Json -Compress -Depth 5)
$changedHash=Get-VrvManifestSha256 ($changedJson | ConvertFrom-Json)
Check 'a changed arm DLL hash changes the manifest identity' ($changedHash -ne $psHash)
$runAbba=Get-Content -Raw (Join-Path $tools 'Run-Abba.ps1')
foreach($field in 'CampaignId','BlockId','BlockOrdinal','RunId','PairId','PairPosition','ArmRole','MinPairs','TargetHalfWidthPercent','Adaptive','Control','DirectMapMaps'){
    Check "Run-Abba carries $field" ($runAbba -match ('\b'+$field+'\b'))
}
$measure=Get-Content -Raw (Join-Path $tools 'Measure-Map-Perf.ps1')
foreach($field in 'CampaignId','BlockId','BlockOrdinal','RunId','PairId','PairPosition','ArmRole','baselineManifest','candidateManifest','configIdentity','scenarioIdentity','measurementToolVersion'){
    Check "Measure-Map-Perf carries $field" ($measure -match ('\b'+$field+'\b'))
}
Check 'Measure-Map-Perf binds Toolhelp records to the mission pid and session' ($measure -match 'pid=\[long\]\$game\.Id' -and $measure -match 'session=\$profileName')
Check 'Measure-Map-Perf records process attribution' ($measure -match 'processes\.csv' -and $measure -match 'cpu_ticks')
foreach($needle in 'campaignDir','attempts','attempt-','probeExit','$LASTEXITCODE','adaptive-termination.json','planSha256','Write-AttemptReceipt','Arm identity'){
    Check "Run-Abba P0-04 carries $needle" ($runAbba -match [regex]::Escape($needle))
}
$summarizer=Get-Content -Raw (Join-Path $tools 'Summarize-Perf.py')
foreach($needle in 'reconciliation','attempt','plan_identity_errors','release-status.json','campaign-reconciliation.json','PERF_WINDOW_DURATION','ENGINE_TPS_RATES','REGRESSION_TOLERANCES_PCT','external_cpu_pct','process_attribution'){
    Check "Summarize-Perf P0 fixes carry $needle" ($summarizer -match [regex]::Escape($needle))
}
$capture=Get-Content -Raw (Join-Path (Split-Path $tools -Parent) 'src/shared/CaptureHost.h')
$perf=Get-Content -Raw (Join-Path (Split-Path $tools -Parent) 'src/shared/PerformanceCapture.h')
Check 'CaptureHost ArmPerformance does not reset telemetry before Arm' ($capture -match 'if\(performance_\.Arm\(\)\) presentation_\.Enable\(true\)' -and $capture -notmatch 'void ArmPerformance\(\)\s*\{\s*performance_\.ResetTelemetry')
Check 'PresentTrace Arm resets telemetry only on Configured to Recording' ($perf -match 'compare_exchange_strong\(expected, State::Recording\)\) return false;\s*ResetTelemetry\(\)')
Write-Host "PASS: $checks performance-lab identity checks"
exit 0
