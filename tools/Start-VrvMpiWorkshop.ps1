<#
.SYNOPSIS
Starts VRV from the installed Workshop item and opens its Internet Create Game lobby.
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory)] [string]$BzDir,
    [string]$ItemId = '3820486276',
    [string]$Password = '',
    [switch]$PlanOnly
)
$ErrorActionPreference = 'Stop'
$log = Join-Path $env:TEMP 'Start-VrvMpiWorkshop.log'
function Write-Log([string]$m){ [IO.File]::AppendAllText($log, (Get-Date).ToString('s')+' '+$m+"`r`n") }
Remove-Item -LiteralPath $log -ErrorAction SilentlyContinue
Write-Log 'start'
try {
    $BzDir = (Resolve-Path -LiteralPath $BzDir).Path
    $exe = Join-Path $BzDir 'battlezone2.exe'
    if (-not (Test-Path -LiteralPath $exe -PathType Leaf)) { throw 'battlezone2.exe was not found.' }
    Write-Log ('exe '+$exe)
    if ($Password -and $Password -notmatch '^[a-zA-Z0-9_-]{1,32}$') {
        throw 'Use 1-32 letters, digits, underscores or hyphens in the password.'
    }
    $itemDir = Join-Path $BzDir "..\..\workshop\content\624970\$ItemId"
    $itemDir = [IO.Path]::GetFullPath($itemDir)
    $mapDir = Join-Path $itemDir 'Catalogue\Missions\Instant\VRV Skirmish'
    if (-not (Test-Path -LiteralPath $mapDir -PathType Container)) { throw 'VRV Workshop maps were not found. Sync the payload first.' }
    $maps = @(Get-ChildItem -LiteralPath $mapDir -Filter '*.bzn' -File -Recurse | Sort-Object FullName)
    if (-not $maps.Count) { throw 'No VRV MPI maps were found in the Workshop item.' }
    Write-Log ('map '+$map.Name)
    $preferred = @($maps | Where-Object { $_.BaseName -match '(?i)barren' })
    $map = if ($preferred.Count) { $preferred[0] } else { $maps[0] }
    if ($map.BaseName -notmatch '^[a-zA-Z0-9 _.-]+$') { throw 'The initial map name contains unsupported console characters.' }

    $commands = @('network.lanonly 0', 'shell.multi.enter')
    if ($Password) { $commands += "network.session.password $Password" }
    $commands += 'network.session.create'
    $commands += ('network.session.svar0 "' + $map.Name + '"')
    $commands += @('shell.multi.createGame', 'network.shell.joinA')

    if ($PlanOnly) {
        return [pscustomobject]@{ Executable = $exe; Arguments = '/nointro'; Commands = $commands; Map = $map.Name }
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
    $steamExe = 'V:\__STORE_V\_SOFT\Steam\steam.exe'
    if (Test-Path -LiteralPath $steamExe -PathType Leaf) {
        Start-Process -FilePath $steamExe -ArgumentList '-applaunch','624970' | Out-Null
    } else {
        Start-Process -FilePath $exe -WorkingDirectory $BzDir -ArgumentList '/nointro' -WindowStyle Normal | Out-Null
    }
    $game = $null
    $until = [DateTime]::UtcNow.AddSeconds(90)
    do {
        Start-Sleep -Milliseconds 500
        $candidates = @(Get-Process -Name battlezone2 -ErrorAction SilentlyContinue)
        foreach ($candidate in $candidates) {
            $candidate.Refresh()
            if ($candidate.MainWindowHandle -ne [IntPtr]::Zero) { $game = $candidate; break }
        }
    } while ((-not $game) -and ([DateTime]::UtcNow -lt $until))
    if (-not $game) { throw 'The game window did not open within 90 seconds.' }
    Write-Log ('game found pid '+$game.Id)
    [void]$game.WaitForInputIdle(10000)
    Start-Sleep -Seconds 12
    $window = $game.MainWindowHandle
    [void][VrvLobbyInput]::SetForegroundWindow($window)
    Write-Log ('foreground set; current '+[VrvLobbyInput]::GetForegroundWindow())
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
    [VrvLobbyInput]::Key(0x11, 0x1D, $false)
    try { Key 0xC0 0x29 } finally { [VrvLobbyInput]::Key(0x11, 0x1D, $true) }
    Start-Sleep -Milliseconds 350
    foreach ($command in $commands) {
        Write-Log ('sending '+$command)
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
    Write-Log ('ERROR: '+$_.Exception.Message)
    if ($PlanOnly) { throw }
    Add-Type -AssemblyName System.Windows.Forms
    [void][System.Windows.Forms.MessageBox]::Show($_.Exception.Message, 'VRV MPI', 'OK', 'Information')
    exit 1
}