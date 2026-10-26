<# Read-only observation of the current local MPI pair; no game suspension. #>
[CmdletBinding()]
param(
    [ValidateRange(1,3600)][int]$Seconds=1800,
    [ValidateRange(250,10000)][int]$IntervalMs=1000,
    [string]$OutputDirectory,
    [switch]$IncludeExisting,
    [switch]$FunctionsOnly
)
$ErrorActionPreference='Stop'

if(-not ('VrvLiveRead' -as [type])) {
    Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
using Microsoft.Win32.SafeHandles;
public static class VrvLiveRead {
    [DllImport("kernel32.dll", SetLastError=true)]
    public static extern IntPtr OpenProcess(int access, bool inherit, int pid);
    [DllImport("kernel32.dll", SetLastError=true)]
    static extern bool ReadProcessMemory(IntPtr h, IntPtr at, byte[] bytes, UIntPtr size, out UIntPtr count);
    [DllImport("kernel32.dll")] public static extern bool CloseHandle(IntPtr h);
    [StructLayout(LayoutKind.Sequential)]
    struct FileInfo {public uint Attr, CLo, CHi, ALo, AHi, WLo, WHi, Volume, SizeHi, SizeLo, Links, IndexHi, IndexLo;}
    [DllImport("kernel32.dll", SetLastError=true)]
    static extern bool GetFileInformationByHandle(SafeFileHandle h, out FileInfo info);
    public static string Identity(SafeFileHandle h) {
        FileInfo i;if(!GetFileInformationByHandle(h,out i)) throw new System.ComponentModel.Win32Exception();
        return i.Volume.ToString("X8")+i.IndexHi.ToString("X8")+i.IndexLo.ToString("X8");
    }
    public static byte[] Read(IntPtr h, long at, int size) {
        if(h==IntPtr.Zero || at<65536 || at>0xffffffffL || size<1 || size>4096 || at+size>0x100000000L) return null;
        byte[] bytes=new byte[size];UIntPtr count;
        return ReadProcessMemory(h,new IntPtr(at),bytes,(UIntPtr)size,out count) && count.ToUInt64()==(ulong)size ? bytes:null;
    }
}
'@
}

function New-LiveCursor([string]$Path,[string]$Name,[switch]$TailOnly) {
    [pscustomobject]@{Path=$Path;Name=$Name;Identity='';Offset=0L;Epoch=0;InitialLength=0L;Pending='';DroppedLines=0;TailOnly=[bool]$TailOnly}
}
function Read-LiveAppend($Cursor,[string]$Directory) {
    # Reopen with sharing, so neither the game's writer nor its log rotation
    # needs to wait for us. File identity detects replacement even if larger.
    if(-not(Test-Path -LiteralPath $Cursor.Path -PathType Leaf)) {return}
    $stream=[IO.FileStream]::new($Cursor.Path,[IO.FileMode]::Open,[IO.FileAccess]::Read,
        ([IO.FileShare]::ReadWrite -bor [IO.FileShare]::Delete))
    try {
        $id=[VrvLiveRead]::Identity($stream.SafeFileHandle)
        if($id -ne $Cursor.Identity -or $stream.Length -lt $Cursor.Offset) {
            $initialEnd=-not $Cursor.Identity -and $Cursor.TailOnly
            if($Cursor.Identity) {++$Cursor.Epoch}
            $Cursor.Identity=$id;$Cursor.Offset=0L;$Cursor.Pending='';$Cursor.InitialLength=$stream.Length
            if($initialEnd) {$Cursor.Offset=$stream.Length}
        }
        $historical=$Cursor.Offset -lt $Cursor.InitialLength
        $size=[int][Math]::Min(262144,[Math]::Max(0,$stream.Length-$Cursor.Offset))
        if(-not $size) {return}
        $stream.Position=$Cursor.Offset;$bytes=[byte[]]::new($size);$read=$stream.Read($bytes,0,$size)
        if(-not $read) {return}
        $dest=Join-Path $Directory ('{0}-{1:D3}.log' -f $Cursor.Name,$Cursor.Epoch)
        $out=[IO.FileStream]::new($dest,[IO.FileMode]::Append,[IO.FileAccess]::Write,[IO.FileShare]::Read)
        try {$out.Write($bytes,0,$read)} finally {$out.Dispose()}
        $Cursor.Offset+=$read
        $text=$Cursor.Pending+[Text.Encoding]::UTF8.GetString($bytes,0,$read)
        $parts=$text.Split([char]10);$Cursor.Pending=$parts[-1]
        if($Cursor.Pending.Length -gt 65536) {$Cursor.Pending='';++$Cursor.DroppedLines}
        for($i=0;$i -lt $parts.Length-1;++$i) {
            $line=$parts[$i].TrimEnd([char]13)
            # Raw logs stay in the private capture; journal only selected
            # diagnostic lines, never lobby passwords or server listings.
            if($line -notmatch '(?i)password|Master server returned' -and
               $line -match 'Resynchronized gamestate|HandleServer_Gamestate|RequestSTJoinLoad|Server is MIA|MW Lag noticed|Updated \d+ turns|Exception|FATAL|ObjectTrace .*fixup_missing') {
                [pscustomobject]@{Utc=[DateTime]::UtcNow.ToString('o');Source=$Cursor.Name;Historical=$historical;Line=$line;Bytes=$read}
            }
        }
        # Return byte accounting independently of whether lines matched.
        [pscustomobject]@{Utc=$null;Source=$Cursor.Name;Historical=$historical;Line=$null;Bytes=$read}
    } finally {$stream.Dispose()}
}
function Read-U32([IntPtr]$Handle,[long]$Address) {
    $bytes=[VrvLiveRead]::Read($Handle,$Address,4)
    if($null -ne $bytes) {[BitConverter]::ToUInt32($bytes,0)}
}
function Read-LiveClock($Peer) {
    $result=[ordered]@{Verified=$Peer.Verified;World=$null;Turn=$null;Tps=$null;Sample='uncoordinated read-only observation'}
    if(-not $Peer.Verified) {return $result}
    $result.World=Read-U32 $Peer.Handle ($Peer.Base+0x45d730)
    $clock=Read-U32 $Peer.Handle ($Peer.Base+0x4c8e18)
    if($clock) {
        $result.Turn=Read-U32 $Peer.Handle ($clock+0x60)
        $tps=[VrvLiveRead]::Read($Peer.Handle,($clock+0xc8),4)
        if($tps) {$value=[BitConverter]::ToSingle($tps,0);if($value -ge 1 -and $value -le 1000){$result.Tps=$value}}
    }
    $result.WorldAfter=Read-U32 $Peer.Handle ($Peer.Base+0x45d730)
    return $result
}
function Write-LiveJson([string]$Path,$Value) {
    $line=ConvertTo-Json -InputObject $Value -Depth 6 -Compress
    [IO.File]::AppendAllText($Path,$line+"`n",[Text.UTF8Encoding]::new($false))
}
if($FunctionsOnly) {return}
. (Join-Path (Split-Path $PSScriptRoot -Parent) 'MpiLab.Common.ps1')

$repo=Split-Path (Split-Path $PSScriptRoot -Parent) -Parent
$lab=Get-MpiLabRoot $repo;$labState=Read-MpiLabState $lab
$launch=Get-Content -LiteralPath (Join-Path $lab 'last-pair-launch.json') -Raw|ConvertFrom-Json
if(-not $OutputDirectory) {$OutputDirectory=Join-Path $lab ('live/'+[DateTime]::UtcNow.ToString('yyyyMMdd-HHmmss')+'-'+[guid]::NewGuid().ToString('N').Substring(0,8))}
$directory=Assert-MpiLabChild $lab $OutputDirectory
if(Test-Path -LiteralPath $directory) {throw 'Live capture directory must be new.'}
New-Item -ItemType Directory -Path $directory|Out-Null
$roots=@(
    (Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games/Battlezone Combat Commander'),
    (Join-Path $lab 'Box/user/current/Documents/My Games/Battlezone Combat Commander')
)
$peers=@();$cursors=@();$memoryCaptures=0;$totalBytes=0L;$events=0;$lastDirectoryScan=[DateTime]::MinValue
$started=[DateTime]::UtcNow;$stop=$started.AddSeconds($Seconds);$reason='duration limit'
try {
    foreach($index in 0..1) {
        $record=$launch.Processes[$index];$process=Get-Process -Id ([int]$record.Pid) -ErrorAction Stop
        if($process.Path -ine $record.Executable) {throw 'Recorded pair process identity changed.'}
        $base=$process.MainModule.BaseAddress.ToInt64()
        $handle=[VrvLiveRead]::OpenProcess(0x0410,$false,$process.Id) # QUERY_INFORMATION | VM_READ only
        $getter=[VrvLiveRead]::Read($handle,($base+0xd5fbd),6)
        $verified=$null -ne $getter -and $getter[0] -eq 0xa1 -and $getter[5] -eq 0xc3 -and
            [BitConverter]::ToUInt32($getter,1) -eq ($base+0x45d730)
        $peers+=[pscustomobject]@{Name=$record.Peer;Process=$process;Handle=$handle;Base=$base;Verified=$verified;Root=$roots[$index];LastCpu=$process.TotalProcessorTime.TotalSeconds;LastUtc=$started;Exited=$false}
        $cursors+=New-LiveCursor (Join-Path $roots[$index] 'VRV/VRV.log') ($record.Peer+'-VRV') -TailOnly:(-not $IncludeExisting)
    }
    Write-LiveJson (Join-Path $directory 'session.jsonl') @{Utc=$started.ToString('o');Candidate=$launch.Candidate;Pids=@($peers|ForEach-Object{$_.Process.Id});LimitSeconds=$Seconds;Access='read-only';ByteLimit=134217728}
    do {
        $now=[DateTime]::UtcNow
        if(Test-Path -LiteralPath (Join-Path $directory 'stop')) {$reason='stop file';break}
        if(($now-$lastDirectoryScan).TotalSeconds -ge 5) {
            foreach($peer in $peers) {
                $file=Get-ChildItem -LiteralPath $peer.Root -File -Filter 'Battlezone*.log'|Sort-Object LastWriteTimeUtc -Descending|Select-Object -First 1
                if($file -and -not($cursors|Where-Object{$_.Path -ieq $file.FullName})) {
                    $cursors+=New-LiveCursor $file.FullName ($peer.Name+'-engine-'+$cursors.Count) -TailOnly:(-not $IncludeExisting)
                }
            }
            $lastDirectoryScan=$now
        }
        foreach($cursor in $cursors) {
            try {$appended=@(Read-LiveAppend $cursor $directory)}
            catch [IO.IOException] {Write-LiveJson (Join-Path $directory 'reader-errors.jsonl') @{Utc=$now.ToString('o');Source=$cursor.Name;Error=$_.Exception.Message};continue}
            foreach($event in $appended) {
                if(-not $event.Line) {$totalBytes+=$event.Bytes;continue}
                ++$events;Write-LiveJson (Join-Path $directory 'events.jsonl') $event
                # Only fresh destination slots, never historical source keys.
                # These small asynchronous reads are not coherent world dumps.
                if(-not $event.Historical -and $memoryCaptures -lt 64 -and $event.Line -match 'ObjectTrace .*action=fixup_missing.*slot=([0-9A-Fa-f]{8})') {
                    $slot=[Convert]::ToInt64($Matches[1],16);$peer=$peers|Where-Object{$cursor.Name.StartsWith($_.Name+'-')}|Select-Object -First 1
                    if($peer -and $slot -ge 65568) {
                        $bytes=[VrvLiveRead]::Read($peer.Handle,($slot-32),96)
                        if($bytes) {[IO.File]::WriteAllBytes((Join-Path $directory ('slot-{0}-{1:D3}-{2:X8}.bin' -f $peer.Name,$memoryCaptures,$slot)),$bytes);++$memoryCaptures}
                    }
                }
            }
        }
        foreach($peer in $peers) {
            if($peer.Exited) {continue}
            $peer.Process.Refresh();$peer.Exited=$peer.Process.HasExited
            if($peer.Exited) {
                Write-LiveJson (Join-Path $directory 'samples.jsonl') @{Utc=$now.ToString('o');Peer=$peer.Name;Pid=$peer.Process.Id;Exited=$true}
                continue
            }
            $elapsed=($now-$peer.LastUtc).TotalSeconds;$cpu=$peer.Process.TotalProcessorTime.TotalSeconds
            $sample=[ordered]@{Utc=$now.ToString('o');Peer=$peer.Name;Pid=$peer.Process.Id;PrivateBytes=$peer.Process.PrivateMemorySize64;WorkingSet=$peer.Process.WorkingSet64;CpuSeconds=$cpu;CpuCorePercent=$(if($elapsed -gt 0){[Math]::Round(100*($cpu-$peer.LastCpu)/$elapsed,2)}else{$null});Responding=$peer.Process.Responding;Native=(Read-LiveClock $peer)}
            Write-LiveJson (Join-Path $directory 'samples.jsonl') $sample
            $peer.LastCpu=$cpu;$peer.LastUtc=$now
        }
        $status=@{Utc=$now.ToString('o');Running=$true;ObserverPid=$PID;Events=$events;CopiedBytes=$totalBytes;SlotSamples=$memoryCaptures;Peers=@($peers|ForEach-Object{@{Peer=$_.Name;Pid=$_.Process.Id;Exited=$_.Exited;VerifiedMemory=$_.Verified}})}
        [IO.File]::WriteAllText((Join-Path $directory 'status.json'),($status|ConvertTo-Json -Depth 4),[Text.UTF8Encoding]::new($false))
        if(@($peers|Where-Object{-not $_.Exited}).Count -eq 0) {$reason='original pair exited';break}
        if($totalBytes -ge 134217728) {$reason='capture byte limit';break}
        Start-Sleep -Milliseconds $IntervalMs
    } while([DateTime]::UtcNow -lt $stop)
} catch {
    $reason='observer error: '+$_.Exception.Message
    throw
} finally {
    # A writer can flush its last failure/shutdown line between the polling
    # read and process exit. Drain those bytes before releasing the observer.
    foreach($cursor in $cursors) {
        try {
            do {
                $drained=0
                foreach($event in @(Read-LiveAppend $cursor $directory)) {
                    if($event.Line) {++$events;Write-LiveJson (Join-Path $directory 'events.jsonl') $event}
                    else {$drained+=$event.Bytes;$totalBytes+=$event.Bytes}
                }
            } while($drained -gt 0 -and $totalBytes -lt 134217728)
        } catch [IO.IOException] {Write-LiveJson (Join-Path $directory 'reader-errors.jsonl') @{Source=$cursor.Name;Error=$_.Exception.Message}}
    }
    foreach($peer in $peers) {if($peer.Handle -ne [IntPtr]::Zero){[VrvLiveRead]::CloseHandle($peer.Handle)|Out-Null};$peer.Process.Dispose()}
    Write-LiveJson (Join-Path $directory 'session.jsonl') @{Utc=[DateTime]::UtcNow.ToString('o');Stopped=$true;Reason=$reason;CopiedBytes=$totalBytes;Events=$events;SlotSamples=$memoryCaptures}
    [IO.File]::WriteAllText((Join-Path $directory 'status.json'),(@{Running=$false;ObserverPid=$PID;Reason=$reason;Events=$events;CopiedBytes=$totalBytes;SlotSamples=$memoryCaptures}|ConvertTo-Json),[Text.UTF8Encoding]::new($false))
}
Write-Output "Live observation saved: $directory"
