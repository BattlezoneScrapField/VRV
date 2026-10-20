$ErrorActionPreference = 'Stop'
$root = Join-Path ([IO.Path]::GetTempPath()) ('VRV-apctrailred-' + [guid]::NewGuid().ToString('N'))
$tools = Join-Path $root 'tools'
New-Item -ItemType Directory -Path $tools -Force | Out-Null
try {
    $generator = [IO.File]::ReadAllText((Join-Path $PSScriptRoot '..\New-AiOverrides.ps1'))
    $generator = $generator.Replace('if ($isApc) {', 'if ($false) { // red control: trail removed')
    [IO.File]::WriteAllText((Join-Path $tools 'New-AiOverrides.ps1'), $generator)
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot '..\Test-AiOverrides.ps1') -Destination (Join-Path $tools 'Test-AiOverrides.ps1')
    & (Join-Path $tools 'Test-AiOverrides.ps1')
    Write-Host "UNEXPECTED: overrides fixture passed without the APC trail."
    exit 1
} catch {
    Write-Host "RED CONTROL OK: $($_.Exception.Message)"
} finally {
    Remove-Item -LiteralPath $root -Recurse -Force -ErrorAction SilentlyContinue
}
