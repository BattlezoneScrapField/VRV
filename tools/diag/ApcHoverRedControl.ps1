$ErrorActionPreference = 'Stop'
$root = Join-Path ([IO.Path]::GetTempPath()) ('VRV-apcred-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path (Join-Path $root 'src\shared') -Force | Out-Null
try {
    $text = [IO.File]::ReadAllText((Join-Path $PSScriptRoot '..\..\src\shared\AiDispatch.cpp'))
    $text = $text.Replace('SetVelocity(h, vel);', '(void)vel; // red control: motion removed')
    [IO.File]::WriteAllText((Join-Path $root 'src\shared\AiDispatch.cpp'), $text)
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot '..\..\src\shared\AiDispatch.h') -Destination (Join-Path $root 'src\shared\AiDispatch.h')
    & (Join-Path $PSScriptRoot '..\Test-ApcHover.ps1') -SourceRoot $root
    Write-Host "UNEXPECTED: fixture passed without the production motion."
    exit 1
} catch {
    Write-Host "RED CONTROL OK: $($_.Exception.Message)"
} finally {
    Remove-Item -LiteralPath $root -Recurse -Force -ErrorAction SilentlyContinue
}
