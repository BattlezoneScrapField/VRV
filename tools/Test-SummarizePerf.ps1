<# Runs the red-first Summarize-Perf.py qualification, directory summarisation,
# controlled/reliability separation, campaign-identity and SAIHANDOFF XV P0
# regression tests.
#>
$ErrorActionPreference='Stop'
$tests=Join-Path $PSScriptRoot 'tests/test_summarize_perf.py'
& python -I $tests
if($LASTEXITCODE){exit $LASTEXITCODE}
$xv=Join-Path $PSScriptRoot 'tests/test_handoff_xv.py'
& python -I $xv
if($LASTEXITCODE){exit $LASTEXITCODE}
$identity=Join-Path $PSScriptRoot 'tests/Test-PerfIdentity.ps1'
if(Test-Path -LiteralPath $identity){& $identity; if($LASTEXITCODE){exit $LASTEXITCODE}}
exit 0
