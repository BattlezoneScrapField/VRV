<#
.SYNOPSIS
Starts VRV and opens its Internet Create Game lobby, ready to choose a map.
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory)] [string]$BzDir,
    [string]$Password = '',
    [switch]$PlanOnly
)
$ErrorActionPreference = 'Stop'
try {
    $BzDir = (Resolve-Path -LiteralPath $BzDir).Path
    $exe = Join-Path $BzDir 'battlezone2.exe'
    if (-not (Test-Path -LiteralPath $exe -PathType Leaf)) { throw 'battlezone2.exe was not found.' }
    if ($Password -and $Password -notmatch '^[a-zA-Z0-9_-]{1,32}$') {
        throw 'Use 1-32 letters, digits, underscores or hyphens in the password.'
    }
    $commands = @('network.lanonly 0', 'shell.multi.enter')
    if ($Password) { $commands += "network.session.password $Password" }
    $commands += 'network.session.create'
    $maps = @(Get-ChildItem -LiteralPath (Join-Path $BzDir 'VRV\Core\Missions\Multiplayer\VRV MPI') -Filter '*.inf' -File -ErrorAction SilentlyContinue | Sort-Object Name)
    if (-not $maps.Count) { throw 'No VRV MPI maps were found. Reinstall VRV before starting its lobby.' }
    $map = @(@($maps | Where-Object { $_.BaseName -match '(?i)aztec' }) + $maps)[0]
    if ($map.BaseName -notmatch '^[a-zA-Z0-9 _.-]+$') { throw 'The initial map name contains unsupported console characters.' }
    $commands += ('network.session.svar0 "' + $map.BaseName + '.bzn"')
    $commands += @('shell.multi.createGame', 'network.shell.joinA')
    if ($PlanOnly) {
        return [pscustomobject]@{ Executable = $exe; Arguments = '/nointro /config VRV.cfg'; Commands = $commands; Map = $map.BaseName }
    }
    if (@(Get-Process battlezone2 -ErrorAction SilentlyContinue).Count) {
        throw 'Close Battlezone Combat Commander before starting VRV MPI.'
    }
    Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
public static class VrvLobbyInput {
    [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr hwnd);
    [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
    [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr hwnd, uint msg, IntPtr w, IntPtr l);
    [DllImport("user32.dll")] public static extern void keybd_event(byte key, byte scan, uint flags, UIntPtr extra);
    public static void Key(byte key, byte scan, bool up) { keybd_event(key, scan, up ? 2u : 0u, UIntPtr.Zero); }
}
'@
    $game = Start-Process -FilePath $exe -WorkingDirectory $BzDir -ArgumentList '/nointro /config VRV.cfg' -WindowStyle Normal -PassThru
    $until = [DateTime]::UtcNow.AddSeconds(60)
    do {
        Start-Sleep -Milliseconds 250
        $game.Refresh()
        if ($game.HasExited) { throw 'The game exited before opening its menu.' }
    } while (($game.MainWindowHandle -eq [IntPtr]::Zero) -and ([DateTime]::UtcNow -lt $until))
    if ($game.MainWindowHandle -eq [IntPtr]::Zero) { throw 'The game window did not open within 60 seconds.' }
    [void]$game.WaitForInputIdle(10000)
    Start-Sleep -Seconds 5
    $window = $game.MainWindowHandle
    [void][VrvLobbyInput]::SetForegroundWindow($window)
    Start-Sleep -Milliseconds 250
    if ([VrvLobbyInput]::GetForegroundWindow() -ne $window) {
        throw 'The game could not receive focus. Open Multiplayer > Internet > Create Game in its menu.'
    }
    function Key([byte]$Vk, [byte]$Scan) {
        if ([VrvLobbyInput]::GetForegroundWindow() -ne $window) { throw 'VRV MPI stopped because another window received focus.' }
        [VrvLobbyInput]::Key($Vk, $Scan, $false)
        Start-Sleep -Milliseconds 60
        [VrvLobbyInput]::Key($Vk, $Scan, $true)
    }
    # The native console runs the same commands as the Internet/Create buttons.
    # Address this process's window only; no mouse coordinates or clipboard.
    [VrvLobbyInput]::Key(0x11, 0x1D, $false)
    try { Key 0xC0 0x29 } finally { [VrvLobbyInput]::Key(0x11, 0x1D, $true) }
    Start-Sleep -Milliseconds 350
    foreach ($command in $commands) {
        if ([VrvLobbyInput]::GetForegroundWindow() -ne $window) { throw 'VRV MPI stopped because another window received focus.' }
        foreach ($ch in $command.ToCharArray()) {
            [void][VrvLobbyInput]::PostMessage($window, 0x0102, [IntPtr][int]$ch, [IntPtr]::Zero)
        }
        Start-Sleep -Milliseconds 100
        Key 0x0D 0x1C
        Start-Sleep -Milliseconds 400
    }
    foreach ($ch in 'iface.deactivate Console'.ToCharArray()) {
        [void][VrvLobbyInput]::PostMessage($window, 0x0102, [IntPtr][int]$ch, [IntPtr]::Zero)
    }
    Start-Sleep -Milliseconds 100
    Key 0x0D 0x1C
} catch {
    if ($PlanOnly) { throw }
    Add-Type -AssemblyName System.Windows.Forms
    [void][System.Windows.Forms.MessageBox]::Show($_.Exception.Message, 'VRV MPI', 'OK', 'Information')
    exit 1
}
