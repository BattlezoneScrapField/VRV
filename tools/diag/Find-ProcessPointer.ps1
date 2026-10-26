param(
  [int]$Id = 27312,
  [string]$Value = "348C1010",
  [int]$Before = 0x60,
  [int]$After = 0xA0,
  [int]$MaxHits = 24
)

$ErrorActionPreference = 'Stop'

$src = @'
using System;
using System.Runtime.InteropServices;
public static class MemScan {
  [StructLayout(LayoutKind.Sequential)]
  public struct MEMORY_BASIC_INFORMATION {
    public IntPtr BaseAddress;
    public IntPtr AllocationBase;
    public uint AllocationProtect;
    public IntPtr RegionSize;
    public uint State;
    public uint Protect;
    public uint Type;
  }
  [DllImport("kernel32.dll", SetLastError=true)]
  public static extern IntPtr OpenProcess(int access, bool inherit, int pid);
  [DllImport("kernel32.dll", SetLastError=true)]
  public static extern bool ReadProcessMemory(IntPtr h, IntPtr addr, byte[] buf, IntPtr size, out IntPtr read);
  [DllImport("kernel32.dll", SetLastError=true)]
  public static extern IntPtr VirtualQueryEx(IntPtr h, IntPtr addr, out MEMORY_BASIC_INFORMATION mbi, IntPtr len);
  [DllImport("kernel32.dll")]
  public static extern bool CloseHandle(IntPtr h);
}
'@
if (-not ('MemScan' -as [type])) { Add-Type -TypeDefinition $src }

$value = [Convert]::ToUInt32(($Value -replace '[^0-9A-Fa-f]', ''), 16)
$pattern = [BitConverter]::GetBytes($value)
$patStr = [Text.Encoding]::GetEncoding(28591).GetString($pattern)

$h = [MemScan]::OpenProcess(0x0410, $false, $Id)
if ($h -eq [IntPtr]::Zero) { throw "OpenProcess failed" }

$mods = (Get-Process -Id $Id).Modules | ForEach-Object { [pscustomobject]@{ Name = $_.ModuleName; Base = $_.BaseAddress.ToInt64(); Size = $_.ModuleMemorySize } }
function Resolve-Ptr([long]$v) {
  foreach ($m in $mods) {
    if ($v -ge $m.Base -and $v -lt ($m.Base + $m.Size)) { return ("{0}+0x{1:X}" -f $m.Name, ($v - $m.Base)) }
  }
  return $null
}

$mbiSize = [Runtime.InteropServices.Marshal]::SizeOf([type]'MemScan+MEMORY_BASIC_INFORMATION')
Write-Host ("MBI size {0}, ptr size {1}" -f $mbiSize, [IntPtr]::Size)
$mbi = New-Object MemScan+MEMORY_BASIC_INFORMATION
$addr = [long]0x10000
$max = [long]0x7FFF0000
$chunk = 8MB
$hits = New-Object System.Collections.ArrayList
$scanned = 0
$script:regionCount = 0
$script:regionBytes = 0

while ($addr -lt $max -and $hits.Count -lt $MaxHits) {
  $r = [MemScan]::VirtualQueryEx($h, [IntPtr]$addr, [ref]$mbi, [IntPtr]$mbiSize)
  if ($r -eq [IntPtr]::Zero) { break }
  $base = $mbi.BaseAddress.ToInt64()
  $size = $mbi.RegionSize.ToInt64()
  $next = $base + $size
  $usable = ($mbi.State -eq 0x1000) -and (($mbi.Protect -band 0x100) -eq 0) -and
            (@(0x02, 0x04, 0x08, 0x20, 0x40, 0x80) -contains ($mbi.Protect -band 0xFF))
  if ($mbi.State -eq 0x1000) { $script:regionCount++; $script:regionBytes += $size }
  if ($usable -and $size -gt 0) {
    $off = [long]0
    while ($off -lt $size -and $hits.Count -lt $MaxHits) {
      $n = [int][Math]::Min($chunk, $size - $off)
      $buf = New-Object byte[] $n
      $read = [IntPtr]::Zero
      if ([MemScan]::ReadProcessMemory($h, [IntPtr]($base + $off), $buf, [IntPtr]$n, [ref]$read) -and $read.ToInt64() -gt 0) {
        $n = [int]$read.ToInt64()
        $s = [Text.Encoding]::GetEncoding(28591).GetString($buf, 0, $n)
        $i = 0
        while ($true) {
          $i = $s.IndexOf($patStr, $i, [StringComparison]::Ordinal)
          if ($i -lt 0) { break }
          [void]$hits.Add([long]($base + $off + $i))
          $i += 1
          if ($hits.Count -ge $MaxHits) { break }
        }
      }
      $off += $n
      $scanned += $n
    }
  }
  if ($next -le $addr) { break }
  $addr = $next
}

Write-Host ("scanned {0:N0} MB of {1:N0} MB committed ({2} regions), hits {3}" -f ($scanned / 1MB), ($regionBytes / 1MB), $regionCount, $hits.Count)

function Read-Mem([long]$a, [int]$size) {
  $buf = New-Object byte[] $size
  $read = [IntPtr]::Zero
  if (-not [MemScan]::ReadProcessMemory($h, [IntPtr]$a, $buf, [IntPtr]$size, [ref]$read)) { return $null }
  $n = [int]$read.ToInt64()
  if ($n -lt $size) { return $buf[0..($n-1)] }
  return $buf
}

$out = New-Object System.Text.StringBuilder
function HexBlock([long]$start, [int]$size) {
  $buf = Read-Mem $start $size
  if ($null -eq $buf) { [void]$out.AppendLine("  <unreadable>"); return }
  for ($i = 0; $i -lt $buf.Length; $i += 16) {
    $line = New-Object System.Text.StringBuilder
    [void]$line.Append(("{0:X8}  " -f ($start + $i)))
    for ($j = 0; $j -lt 16; $j++) {
      if (($i + $j) -lt $buf.Length) { [void]$line.Append(("{0:X2} " -f $buf[$i+$j])) } else { [void]$line.Append("   ") }
      if ($j -eq 7) { [void]$line.Append(' ') }
    }
    [void]$line.Append(' |')
    for ($j = 0; $j -lt 16; $j++) {
      if (($i + $j) -lt $buf.Length) {
        $c = $buf[$i+$j]
        if ($c -ge 32 -and $c -lt 127) { [void]$line.Append([char]$c) } else { [void]$line.Append('.') }
      }
    }
    [void]$line.Append('|')
    if (($i + 4) -le $buf.Length) {
      $w = [BitConverter]::ToUInt32($buf, $i)
      $name = Resolve-Ptr ([long]$w)
      if ($name) { [void]$line.Append("   <- $name") }
      elseif ($w -gt 0x10000 -and $w -lt 0x7FFFFFFF) { [void]$line.Append(("   <- ?0x{0:X}" -f $w)) }
    }
    [void]$out.AppendLine($line.ToString())
  }
}

foreach ($hit in $hits) {
  [void]$out.AppendLine(("=== holder hit at 0x{0:X} ===" -f $hit))
  HexBlock ([long]($hit - $Before)) ($Before + $After)
  [void]$out.AppendLine("")
}

[void]$out.AppendLine(("=== target 0x{0:X} itself ===" -f ([long]$value)))
HexBlock ([long]$value - 0x40) 0x100

[MemScan]::CloseHandle($h) | Out-Null
$out.ToString()
