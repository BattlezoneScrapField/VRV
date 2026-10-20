param(
    [int]$IntervalSeconds = 2,
    [string]$LogPath = (Join-Path $env:USERPROFILE 'Documents\My Games\Battlezone Combat Commander\VRV\VRV.log')
)
Write-Host "VrvWatchdog: monitoring battlezone2.exe every $IntervalSeconds s. Press Ctrl+C to stop."
$lastLines = 0
if (Test-Path -LiteralPath $LogPath) { $lastLines = (Get-Content -LiteralPath $LogPath | Measure-Object).Count }
while ($true) {
    $proc = Get-Process -Name battlezone2 -ErrorAction SilentlyContinue | Select-Object -First 1
    if (-not $proc) {
        Write-Host "battlezone2.exe is not running. Watchdog stopped."
        break
    }
    $cpu0 = $proc.CPU
    $mem0 = [math]::Round($proc.WorkingSet64 / 1MB, 1)
    Start-Sleep -Seconds $IntervalSeconds
    $proc.Refresh()
    $cpu1 = $proc.CPU
    $mem1 = [math]::Round($proc.WorkingSet64 / 1MB, 1)
    $cpuDelta = [math]::Round(($cpu1 - $cpu0) / $IntervalSeconds * 100, 1)
    $responding = $proc.Responding
    $newLines = 0
    if (Test-Path -LiteralPath $LogPath) {
        $nowLines = (Get-Content -LiteralPath $LogPath | Measure-Object).Count
        $newLines = $nowLines - $lastLines
        $lastLines = $nowLines
    }
    $state = if ($responding) { 'RESPONDING' } else { 'NOT RESPONDING' }
    Write-Host ("{0}  CPU {1,6}%  MEM {2,7} MB  LOG +{3,4} lines  {4}" -f (Get-Date -Format 'HH:mm:ss'), $cpuDelta, $mem1, $newLines, $state)
}