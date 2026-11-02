<# Reject multichannel owned WAVs and generated silent replacements. #>
[CmdletBinding()]
param([string]$SourceRoot = (Split-Path $PSScriptRoot -Parent))
$ErrorActionPreference = 'Stop'
$checked = 0
foreach ($folder in @('sound', 'extras', 'mod/Data')) {
    foreach ($file in Get-ChildItem -LiteralPath (Join-Path $SourceRoot $folder) -Recurse:($folder -ne 'sound') -File -Filter '*.wav') {
        $reader = [IO.BinaryReader]::new([IO.File]::OpenRead($file.FullName))
        try {
            if ([Text.Encoding]::ASCII.GetString($reader.ReadBytes(4)) -cne 'RIFF') { throw "Invalid WAV: $file" }
            $null = $reader.ReadUInt32()
            if ([Text.Encoding]::ASCII.GetString($reader.ReadBytes(4)) -cne 'WAVE') { throw "Invalid WAV: $file" }
            $found = $false
            while ($reader.BaseStream.Position + 8 -le $reader.BaseStream.Length) {
                $id = [Text.Encoding]::ASCII.GetString($reader.ReadBytes(4))
                $size = $reader.ReadUInt32()
                $end = $reader.BaseStream.Position + [long]$size
                if ($end -gt $reader.BaseStream.Length) { throw "Truncated WAV: $file" }
                if ($id -ceq 'fmt ') {
                    if ($size -lt 16) { throw "Truncated format: $file" }
                    $null = $reader.ReadUInt16()
                    $channels = $reader.ReadUInt16()
                    if ($channels -ne 1) { throw "Expected mono, found $channels channels: $file" }
                    $found = $true
                    break
                }
                $reader.BaseStream.Position = $end + ($size % 2)
            }
            if (-not $found) { throw "Missing WAV format: $file" }
            ++$checked
        } finally { $reader.Dispose() }
    }
}
$silent = 0
foreach ($line in Get-Content -LiteralPath (Join-Path $SourceRoot 'extras/less_sound/silent.txt')) {
    if (-not $line -or $line.StartsWith('#')) { continue }
    $fields = $line.Split(' ')
    if ($fields.Count -ne 7 -or $fields[1] -ne '1') { throw "Expected mono silent sound: $line" }
    ++$silent
}
Write-Host "PASS: $checked mono WAVs and $silent mono silent replacements."
