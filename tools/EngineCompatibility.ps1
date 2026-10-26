# Read-only PE/SDK checks. An import PASS is not a gameplay or hook-signature verdict.
function Find-VrvDumpbin {
    $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    if(-not (Test-Path -LiteralPath $vswhere)) {throw 'MSVC dumpbin is required for the read-only import check.'}
    $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
    $tool=Get-ChildItem -LiteralPath (Join-Path $vs 'VC\Tools\MSVC') -Directory | Sort-Object Name -Descending |
        ForEach-Object {Join-Path $_.FullName 'bin\Hostx64\x86\dumpbin.exe'} | Where-Object {Test-Path -LiteralPath $_} | Select-Object -First 1
    if(-not $tool) {throw 'MSVC dumpbin was not found.'}
    return $tool
}
function Read-VrvPeIdentity([string]$Path) {
    $file=(Resolve-Path -LiteralPath $Path).Path
    $stream=[IO.File]::OpenRead($file);$reader=[IO.BinaryReader]::new($stream)
    try {
        if($stream.Length -lt 0x100 -or $reader.ReadUInt16() -ne 0x5a4d) {throw "Not a PE image: $file"}
        $stream.Position=0x3c;$offset=$reader.ReadInt32()
        if($offset -lt 64 -or $offset+0x54 -gt $stream.Length) {throw "Invalid PE header: $file"}
        $stream.Position=$offset
        if($reader.ReadUInt32() -ne 0x4550) {throw "Invalid PE signature: $file"}
        $machine=$reader.ReadUInt16();$stream.Position=$offset+8;$stamp=$reader.ReadUInt32()
        $stream.Position=$offset+24;$magic=$reader.ReadUInt16();$stream.Position=$offset+0x50;$size=$reader.ReadUInt32()
    } finally {$reader.Dispose()}
    [pscustomobject]@{Path=$file;Version=([Diagnostics.FileVersionInfo]::GetVersionInfo($file)).FileVersion;
        Machine=$machine;OptionalMagic=$magic;Timestamp=$stamp;ImageSize=$size;SHA256=(Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash}
}
function Get-VrvExportNames([string[]]$Lines) {
    $names=[Collections.Generic.HashSet[string]]::new([StringComparer]::Ordinal)
    foreach($line in $Lines) {if($line -match '^\s+\d+\s+[0-9A-Fa-f]+\s+[0-9A-Fa-f]+\s+(\S+)') {$null=$names.Add($Matches[1])}}
    if(-not $names.Count) {throw 'No engine exports found; no compatibility verdict is possible.'}
    return ,$names
}
function Get-VrvImportNames([string[]]$Lines,[string]$Module) {
    $current='';$names=[Collections.Generic.HashSet[string]]::new([StringComparer]::Ordinal);$ordinal=$false
    foreach($line in $Lines) {
        if($line -match '^\s+([\w.-]+\.(?:exe|dll))\s*$') {$current=$Matches[1]}
        if($current -ine $Module) {continue}
        if($line -match '^\s+Ordinal\s+') {$ordinal=$true}
        elseif($line -match '^\s+[0-9A-Fa-f]+\s+(\?\S+|[A-Za-z_]\S*)\s*$') {$null=$names.Add($Matches[1])}
    }
    if($ordinal) {throw 'Ordinal-only engine imports require a separate ABI check; PASS refused.'}
    if(-not $names.Count) {throw "No imports from $Module found; PASS refused."}
    return ,$names
}
function Get-VrvEngineCompatibility([string]$GameExe,[string[]]$Dlls,[string]$Dumpbin,
    [string]$Module='battlezone2.exe',[uint32]$ExpectedTimestamp=0,[uint32]$ExpectedImageSize=0) {
    $engine=Read-VrvPeIdentity $GameExe
    $lines=@(& $Dumpbin /nologo /exports $engine.Path)
    if($LASTEXITCODE) {throw 'Engine export inspection failed.'}
    $exports=Get-VrvExportNames $lines
    $results=@(foreach($dll in $Dlls) {
        $identity=Read-VrvPeIdentity $dll
        $lines=@(& $Dumpbin /nologo /imports $identity.Path)
        if($LASTEXITCODE) {throw "DLL import inspection failed: $dll"}
        $required=Get-VrvImportNames $lines $Module
        $missing=@($required | Where-Object {-not $exports.Contains($_)} | Sort-Object)
        $sameArchitecture=$identity.Machine -eq $engine.Machine -and $identity.OptionalMagic -eq $engine.OptionalMagic
        [pscustomobject]@{DLL=[IO.Path]::GetFileName($dll);SHA256=$identity.SHA256;RequiredImports=$required.Count;
            MissingImports=$missing;SameArchitecture=$sameArchitecture;ImportsAvailable=($sameArchitecture -and $missing.Count -eq 0)}
    })
    if(-not $results.Count) {throw 'No mission DLLs were checked; PASS refused.'}
    if((Get-FileHash -LiteralPath $engine.Path -Algorithm SHA256).Hash -ne $engine.SHA256) {throw 'Engine changed during compatibility inspection.'}
    $available=@($results | Where-Object {-not $_.ImportsAvailable}).Count -eq 0
    $native=$engine.Machine -eq 0x14c -and $engine.OptionalMagic -eq 0x10b -and
        $engine.Timestamp -eq $ExpectedTimestamp -and $engine.ImageSize -eq $ExpectedImageSize
    $status=if(-not $available) {'INCOMPATIBLE_ENGINE_IMPORTS'} elseif(-not $native) {'SDK_IMPORTS_AVAILABLE_NATIVE_METADATA_MISMATCH'} else {'SDK_IMPORTS_AVAILABLE_NATIVE_SIGNATURES_UNVERIFIED'}
    [pscustomobject]@{Schema=1;CapturedUtc=[DateTime]::UtcNow.ToString('o');Engine=$engine;SDKImportsAvailable=$available;
        NativeMetadataMatches=$native;NativeExpectedTimestamp=$ExpectedTimestamp;NativeExpectedImageSize=$ExpectedImageSize;
        Status=$status;Missions=$results;Gameplay='UNVERIFIED';
        Limits='Checks static engine imports and PE metadata only. Metadata match does not prove native byte signatures or gameplay; mismatch rejects version-bound native paths.'}
}
