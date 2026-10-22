param(
    [int]$IntervalSeconds = 2,
    [string]$LogPath = (Join-Path $env:USERPROFILE 'Documents\My Games\Battlezone Combat Commander\VRV\VRV.log'),
    # A game that stops responding this long gets one hang dump (threads,
    # stacks and modules, no full memory) beside VRV.log, so the place it
    # hangs in can be read after it is closed; 0 none.
    [int]$DumpAfterSeconds = 10
)
# VRV.log is watched by its size only: VrvLog opens the file denying others
# write access, and reading it while the game writes loses the game's line.
Add-Type -TypeDefinition @'
using System;
using System.IO;
using System.Runtime.InteropServices;
public static class VrvDump {
    [DllImport("dbghelp.dll", SetLastError = true)]
    static extern bool MiniDumpWriteDump(IntPtr process, uint processId, IntPtr file, uint type, IntPtr exception, IntPtr user, IntPtr callback);
    // MiniDumpWithThreadInfo | MiniDumpWithIndirectlyReferencedMemory | MiniDumpWithDataSegs
    public static bool Write(System.Diagnostics.Process p, string path) {
        using (FileStream f = new FileStream(path, FileMode.Create, FileAccess.ReadWrite, FileShare.None))
            return MiniDumpWriteDump(p.Handle, (uint)p.Id, f.SafeFileHandle.DangerousGetHandle(), 0x1000 | 0x40 | 0x1, IntPtr.Zero, IntPtr.Zero, IntPtr.Zero);
    }
}
'@
Write-Host "VrvWatchdog: monitoring battlezone2.exe every $IntervalSeconds s. Press Ctrl+C to stop."
function LogSize { if (Test-Path -LiteralPath $LogPath) { (Get-Item -LiteralPath $LogPath).Length } else { 0 } }
$lastSize = LogSize
$hungSince = $null
$dumped = $false
while ($true) {
    $proc = Get-Process -Name battlezone2 -ErrorAction SilentlyContinue | Select-Object -First 1
    if (-not $proc) {
        Write-Host "battlezone2.exe is not running. Watchdog stopped."
        break
    }
    $cpu0 = $proc.CPU
    Start-Sleep -Seconds $IntervalSeconds
    $proc.Refresh()
    $cpu1 = $proc.CPU
    $mem1 = [math]::Round($proc.WorkingSet64 / 1MB, 1)
    $cpuDelta = [math]::Round(($cpu1 - $cpu0) / $IntervalSeconds * 100, 1)
    $responding = $proc.Responding
    $size = LogSize
    $grown = $size - $lastSize
    $lastSize = $size
    $state = if ($responding) { 'RESPONDING' } else { 'NOT RESPONDING' }
    Write-Host ("{0}  CPU {1,6}%  MEM {2,7} MB  LOG +{3,6} bytes  {4}" -f (Get-Date -Format 'HH:mm:ss'), $cpuDelta, $mem1, $grown, $state)
    if ($responding) { $hungSince = $null; continue }
    if (-not $hungSince) { $hungSince = Get-Date }
    if (($DumpAfterSeconds -gt 0) -and -not $dumped -and (((Get-Date) - $hungSince).TotalSeconds -ge $DumpAfterSeconds)) {
        $dump = Join-Path (Split-Path $LogPath -Parent) ('hang-{0}.dmp' -f (Get-Date -Format 'yyyyMMdd-HHmmss'))
        $dumped = $true
        if ([VrvDump]::Write($proc, $dump)) { Write-Host "Hang dump written: $dump (send it to the developer; the game can be closed now)" }
        else { Write-Host "Hang dump failed: error $([Runtime.InteropServices.Marshal]::GetLastWin32Error())" }
    }
}
