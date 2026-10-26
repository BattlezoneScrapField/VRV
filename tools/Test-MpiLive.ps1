<# Verify live-reader sharing, incremental reads, partial lines and rotation. #>
[CmdletBinding()]
param([string]$ReaderSource)
$ErrorActionPreference='Stop'
$reader=if($ReaderSource){(Resolve-Path -LiteralPath $ReaderSource).Path}else{Join-Path $PSScriptRoot 'diag/Watch-MpiLive.ps1'}
. $reader -FunctionsOnly
$temporary=Join-Path ([IO.Path]::GetTempPath()) ('VRV-live-reader-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $temporary|Out-Null
$inputPath=Join-Path $temporary 'source.log';$previousPath=Join-Path $temporary 'previous.log'
$writer=$null;$script:checks=0
function Check([bool]$Value,[string]$Message) {++$script:checks;if(-not $Value){throw $Message}}
function Append-Text([string]$Text) {$bytes=[Text.Encoding]::UTF8.GetBytes($Text);$writer.Write($bytes,0,$bytes.Length);$writer.Flush()}
try {
    $writer=[IO.FileStream]::new($inputPath,[IO.FileMode]::CreateNew,[IO.FileAccess]::Write,
        ([IO.FileShare]::ReadWrite -bor [IO.FileShare]::Delete))
    Append-Text "ordinary line`nResynchronized gamestate to server at timestep 10`n"
    $cursor=New-LiveCursor $inputPath 'fixture'
    $records=@(Read-LiveAppend $cursor $temporary)
    Check (@($records|Where-Object Line).Count -eq 1) 'Read a selected event while the writer remains open.'
    $raw=Join-Path $temporary 'fixture-000.log'
    Check ([IO.File]::ReadAllBytes($raw).Length -eq $writer.Length) 'Raw capture retains all source bytes.'
    Check (@(Read-LiveAppend $cursor $temporary).Count -eq 0) 'Idle polling does not duplicate captured bytes.'
    Append-Text 'Resynchronized gamestate to server at timestep 11'
    $records=@(Read-LiveAppend $cursor $temporary)
    Check (@($records|Where-Object Line).Count -eq 0) 'Partial event is held until its newline arrives.'
    Append-Text "`n"
    $records=@(Read-LiveAppend $cursor $temporary)
    Check (@($records|Where-Object Line).Count -eq 1 -and $records[0].Line.EndsWith('11')) 'A split event is emitted exactly once.'
    Check (-not $records[0].Historical) 'Appended events are distinct from the initial history.'
    $tail=New-LiveCursor $inputPath 'tail' -TailOnly
    Check (@(Read-LiveAppend $tail $temporary).Count -eq 0) 'Default live attachment can start at EOF without replaying history.'
    $oldLength=$writer.Length;$writer.Dispose();$writer=$null
    foreach($path in @($inputPath,$previousPath)) {
        if(-not [IO.Path]::GetFullPath($path).StartsWith([IO.Path]::GetFullPath($temporary).TrimEnd('\')+'\',[StringComparison]::OrdinalIgnoreCase)) {throw 'Fixture move escaped its owned directory.'}
    }
    Move-Item -LiteralPath $inputPath -Destination $previousPath
    [IO.File]::WriteAllText($inputPath,('x'*([int]$oldLength+16))+"`nServer is MIA`n",[Text.UTF8Encoding]::new($false))
    $records=@(Read-LiveAppend $tail $temporary)
    Check ($tail.Epoch -eq 1 -and @($records|Where-Object Line).Count -eq 1) 'File identity detects rotation to a larger replacement.'
    Check (Test-Path -LiteralPath (Join-Path $temporary 'tail-001.log')) 'Rotation uses a separate capture epoch.'
    [IO.File]::WriteAllText($inputPath,"MW Lag noticed`n",[Text.UTF8Encoding]::new($false))
    $records=@(Read-LiveAppend $tail $temporary)
    Check ($tail.Epoch -eq 2 -and @($records|Where-Object Line).Count -eq 1) 'In-place truncation is detected as well.'
    $writer=[IO.FileStream]::new($inputPath,[IO.FileMode]::Append,[IO.FileAccess]::Write,[IO.FileShare]::ReadWrite)
    Append-Text "password=private Resynchronized gamestate`nMaster server returned gamestate`n"
    $records=@(Read-LiveAppend $tail $temporary)
    Check (@($records|Where-Object Line).Count -eq 0) 'Credential and server-list lines never enter the event journal.'
    $bytes=[Text.Encoding]::UTF8.GetBytes("Server is MIA`n");$writer.Write($bytes,0,$bytes.Length)
    $writer.Dispose();$writer=$null
    $records=@(Read-LiveAppend $tail $temporary)
    Check (@($records|Where-Object Line).Count -eq 1) 'A final writer-close flush remains available for the exit drain.'
    Write-Output "PASS: $script:checks live reader checks."
} finally {
    if($writer){$writer.Dispose()}
    # This unique test directory is owned, contains files only and is never
    # recursively removed or traversed through another shell.
    if((Split-Path $temporary -Leaf) -notlike 'VRV-live-reader-*') {throw 'Unexpected live-reader fixture path.'}
    foreach($file in Get-ChildItem -LiteralPath $temporary -File) {Remove-Item -LiteralPath $file.FullName}
    Remove-Item -LiteralPath $temporary
}
