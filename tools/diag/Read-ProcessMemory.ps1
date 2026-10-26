param(
  [int]$Id = 27312,
  [string[]]$Addrs = @(),
  [int]$Before = 0x40,
  [int]$After = 0x140,
  [string]$OutDir = ".freebuff/memdump"
)

$ErrorActionPreference = 'Stop'
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null

$src = @'
using System;
using System.Runtime.InteropServices;
public static class Mem {
  [DllImport("kernel32.dll", SetLastError=true)]
  public static extern IntPtr OpenProcess(int access, bool inherit, int pid);
  [DllImport("kernel32.dll", SetLastError=true)]
  public static extern bool ReadProcessMemory(IntPtr h, IntPtr addr, byte[] buf, IntPtr size, out IntPtr read);
  [DllImport("kernel32.dll")]
  public static extern bool CloseHandle(IntPtr h);
}
'@
if (-not ('Mem' -as [type])) { Add-Type -TypeDefinition $src }

$h = [Mem]::OpenProcess(0x0410, $false, $Id)   # QUERY_INFORMATION | VM_READ
if ($h -eq [IntPtr]::Zero) { throw "OpenProcess failed: $([ComponentModel.Win32Exception]::new([Runtime.InteropServices.Marshal]::GetLastWin32Error()).Message)" }

function Read-Mem([long]$addr, [int]$size) {
  $buf = New-Object byte[] $size
  $read = [IntPtr]::Zero
  $ok = [Mem]::ReadProcessMemory($h, [IntPtr]$addr, $buf, [IntPtr]$size, [ref]$read)
  if (-not $ok) { return $null }
  $n = [int]$read
  if ($n -lt $size) { $buf = $buf[0..($n-1)] }
  return $buf
}

$mods = (Get-Process -Id $Id).Modules | ForEach-Object { [pscustomobject]@{ Name = $_.ModuleName; Base = $_.BaseAddress.ToInt64(); Size = $_.ModuleMemorySize } }

function Resolve-Ptr([long]$v) {
  foreach ($m in $mods) {
    if ($v -ge $m.Base -and $v -lt ($m.Base + $m.Size)) { return ("{0}+0x{1:X}" -f $m.Name, ($v - $m.Base)) }
  }
  return $null
}

$flat = @()
foreach ($chunk in $Addrs) { $flat += ($chunk -split '[,;\s]+') }
$Addrs = $flat
$report = New-Object System.Text.StringBuilder
foreach ($a in $Addrs) {
  $a = ($a -replace '[^0-9A-Fa-f]', '')
  $addr = [Convert]::ToInt64($a, 16)
  $start = [long]($addr - $Before)
  $size = [int]($Before + $After)
  $buf = Read-Mem $start $size
  [void]$report.AppendLine(("=== 0x{0:X} (read from 0x{1:X}, {2} bytes) ===" -f $addr, $start, $(if ($buf) { $buf.Length } else { 0 })))
  if ($null -eq $buf) { [void]$report.AppendLine("  <unreadable>"); continue }

  # raw bytes on disk for offline analysis
  [IO.File]::WriteAllBytes((Join-Path $OutDir ("${a}.bin")), $buf)

  for ($i = 0; $i -lt $buf.Length; $i += 16) {
    $line = New-Object System.Text.StringBuilder
    $cur = $start + $i
    [void]$line.Append(("{0:X8}  " -f $cur))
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

    # annotate the first dword of each line as a possible pointer
    if (($i + 4) -le $buf.Length) {
      $w = [BitConverter]::ToUInt32($buf, $i)
      $name = Resolve-Ptr ([long]$w)
      if ($name) { [void]$line.Append("   <- $name") }
      elseif ($w -gt 0x10000 -and $w -lt 0x7FFFFFFF) { [void]$line.Append(("   <- ?0x{0:X}" -f $w)) }
    }
    [void]$report.AppendLine($line.ToString())
  }
}
[Mem]::CloseHandle($h) | Out-Null
$report.ToString()
