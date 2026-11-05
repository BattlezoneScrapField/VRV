<# Native map metadata retains IA/MPI semantics and owns only tiny listing markers. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$generator=Join-Path $repo 'tools/New-SkirmishMaps.ps1'
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-native-catalogue-'+[guid]::NewGuid().ToString('N'))
$source=Join-Path $work 'source'; $metadata=Join-Path $work 'metadata'; $markers=Join-Path $work 'markers'
New-Item -ItemType Directory -Path $source | Out-Null
$script:checks=0
function Assert([bool]$condition,[string]$message) {$script:checks++;if(-not $condition){throw $message}}
function Read-Section([string]$path,[string]$sectionName) {
    $result=@{};$section=''
    foreach($line in [IO.File]::ReadAllLines($path)) {
        if($line -match '^\s*\[([^\]]+)\]') {$section=$Matches[1];continue}
        if($section -ine $sectionName -or $line -notmatch '^\s*([^=\s]+)\s*=\s*(.*)$') {continue}
        $key=$Matches[1];$value=$Matches[2];$quoted=$false
        for($i=0;$i -lt $value.Length;$i++) {
            if($value[$i] -eq '"') {$quoted=-not $quoted;continue}
            if(-not $quoted -and ($value[$i] -eq ';' -or ($value[$i] -eq '/' -and $i+1 -lt $value.Length -and $value[$i+1] -eq '/'))) {$value=$value.Substring(0,$i);break}
        }
        Assert (-not $result.ContainsKey($key)) "Duplicate $sectionName key $key."
        $result[$key]=$value.Trim().Trim('"')
    }
    return $result
}
function Refuse([scriptblock]$action,[string]$message) {$refused=$false;try{& $action | Out-Null}catch{$refused=$true};Assert $refused $message}
try {
    $hashes=@{}
    foreach($layout in @('team','ffa')) {
        $team=[int]($layout -eq 'team');$name='native_'+$layout
        $paths=if($team){'Enemy_6 Enemy_7'}else{'Player_1 Player_2 Enemy_6'}
        $bzn="binarySave [1] = false`r`ndllName = strategy02.dll`r`nmsn_filename = $name.bzn`r`n$paths`r`n"
        $inf="// PRIVATE SOURCE SENTINEL`r`n[DESCRIPTION]`r`nmissionName = `"Native $layout`"`r`nmapTga = `"preview.tga`"`r`nmapDesc = `"description.des`"`r`n[NetVars]`r`nivar3 = $team`r`nivar7 = 9`r`nivar91 = 77`r`nivar2Min = 1`r`nivar2Max = 8`r`nsvar15 = `"custom//kept`" // original comment`r`n"
        [IO.File]::WriteAllText((Join-Path $source "$name.bzn"),$bzn,[Text.Encoding]::ASCII)
        [IO.File]::WriteAllText((Join-Path $source "$name.inf"),$inf,[Text.Encoding]::ASCII)
    }
    # A map the owner took out of the lists (T-657), complete in every way.
    $removed=[IO.File]::ReadAllText((Join-Path $source 'native_team.inf')).Replace('Native team','Terrace 2')
    [IO.File]::WriteAllText((Join-Path $source 'vsrterrace2.inf'),$removed,[Text.Encoding]::ASCII)
    [IO.File]::WriteAllText((Join-Path $source 'vsrterrace2.bzn'),[IO.File]::ReadAllText((Join-Path $source 'native_team.bzn')).Replace('native_team','vsrterrace2'),[Text.Encoding]::ASCII)
    foreach($file in Get-ChildItem -LiteralPath $source -File) {$hashes[$file.Name]=(Get-FileHash -LiteralPath $file.FullName).Hash}
    $legacyIa=Join-Path $work 'legacy-ia';$legacyMpi=Join-Path $work 'legacy-mpi'
    & $generator -Source @($source) -OutDir $legacyIa -MpiOutDir $legacyMpi | Out-Null
    $count=& $generator -Source @($source) -OutDir $metadata -ReuseSourceMap -CatalogueOutDir $markers
    Assert ($count -eq 2) 'Native catalogue omitted a supported layout or kept a removed map.'
    Assert (@(Get-ChildItem -LiteralPath $metadata,$markers -Recurse -File -Filter 'vsrterrace2*').Count -eq 0) 'Terrace 2 was taken out of the lists (T-657).'
    Assert (@(Get-ChildItem -LiteralPath $metadata -Recurse -File -Filter '*.bzn').Count -eq 0) 'Metadata mount contains map geometry/listing markers.'
    Assert (@(Get-ChildItem -LiteralPath $metadata -Recurse -File -Filter '*.inf').Count -eq 2) 'Each map must have one shared description.'
    foreach($layout in @('team','ffa')) {
        $name='native_'+$layout;$inf=Join-Path $metadata "$name/$name.inf";$marker=Join-Path $markers "$name/$name.bzn"
        Assert ([IO.File]::ReadAllText($marker) -ceq "// VRV catalogue marker. Load geometry from higher-priority subscribed originals.`r`n") 'Marker includes unexpected source data.'
        Assert ((Get-Item -LiteralPath $marker).Length -lt 128) 'Marker is not a tiny original listing record.'
        Assert (-not [IO.File]::ReadAllText($inf).Contains('PRIVATE SOURCE SENTINEL')) 'Native description copied the source file body.'
        $ia=Read-Section $inf 'DESCRIPTION';$wantIa=Read-Section (Join-Path $legacyIa "$name/${name}_vrv.inf") 'DESCRIPTION'
        Assert ($ia.Count -eq $wantIa.Count) 'IA field inventory changed.'
        # The pool editor's map number (PlayRoll.h MapId) is the listed file's:
        # native_x.bzn and native_x_vrv.bzn are two maps to the shell.
        foreach($key in $wantIa.Keys) {if($key -cne 'options_instant_float30') {Assert ($ia[$key] -ceq $wantIa[$key]) "Native IA field $key changed."}}
        Assert ($ia.options_instant_float30 -match '^[1-9]\d*\.0$' -and $wantIa.options_instant_float30 -match '^[1-9]\d*\.0$' -and $ia.options_instant_float30 -ne $wantIa.options_instant_float30) 'Each listed map needs its own pool number.'
        $mpi=Read-Section $inf 'NetVars';$wantMpi=Read-Section (Join-Path $legacyMpi "$name.inf") 'NetVars'
        Assert ($mpi.Count -eq $wantMpi.Count) 'MPI field inventory changed.'
        foreach($key in $wantMpi.Keys) {Assert ($mpi[$key] -ceq $wantMpi[$key]) "Native MPI field $key changed."}
        Assert ($mpi.ivar91 -eq '77' -and $mpi.svar15 -ceq 'custom//kept') 'Unrelated source NetVars were not preserved.'
    }
    & $generator -Source @($source) -OutDir $metadata -ReuseSourceMap -CatalogueOutDir $markers | Out-Null
    foreach($file in Get-ChildItem -LiteralPath $source -File) {Assert ((Get-FileHash -LiteralPath $file.FullName).Hash -eq $hashes[$file.Name]) 'Source map or description changed.'}
    Refuse {& $generator -Source @($source) -OutDir $metadata -CatalogueOutDir $markers} 'Markers were accepted without original-map reuse.'
    Refuse {& $generator -Source @($source) -OutDir $metadata -ReuseSourceMap -CatalogueOutDir $metadata} 'Marker and metadata mounts overlap.'
    Refuse {& $generator -Source @($source) -OutDir $metadata -ReuseSourceMap -CatalogueOutDir (Join-Path $source 'nested')} 'Markers can overwrite source data.'
    Refuse {& $generator -Source @($source) -OutDir $source -ReuseSourceMap -CatalogueOutDir $markers} 'Metadata can overwrite source data.'
    Refuse {& $generator -Source @($source) -OutDir $metadata -ReuseSourceMap -CatalogueOutDir $markers -MpiOutDir $legacyMpi} 'Duplicate native INF descriptions were accepted.'
    $foreign=Join-Path $markers 'native_team/native_team.bzn'
    [IO.File]::WriteAllText($foreign,'foreign geometry',[Text.Encoding]::ASCII)
    $foreignHash=(Get-FileHash -LiteralPath $foreign).Hash
    Refuse {& $generator -Source @($source) -OutDir $metadata -ReuseSourceMap -CatalogueOutDir $markers} 'Foreign marker destination was overwritten.'
    Assert ((Get-FileHash -LiteralPath $foreign).Hash -eq $foreignHash) 'Foreign marker bytes changed.'
    [IO.File]::WriteAllText($foreign,"// VRV catalogue marker. Load geometry from higher-priority subscribed originals.`r`n",[Text.Encoding]::ASCII)
    $foreignInfo=Join-Path $metadata 'native_team/native_team.inf'
    [IO.File]::WriteAllText($foreignInfo,'foreign description',[Text.Encoding]::ASCII)
    $foreignInfoHash=(Get-FileHash -LiteralPath $foreignInfo).Hash
    Refuse {& $generator -Source @($source) -OutDir $metadata -ReuseSourceMap -CatalogueOutDir $markers} 'Foreign metadata destination was overwritten.'
    Assert ((Get-FileHash -LiteralPath $foreignInfo).Hash -eq $foreignInfoHash) 'Foreign description bytes changed.'
    Write-Host "PASS: $script:checks native catalogue, IA/MPI semantics and source preservation checks."
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-native-catalogue-*') {throw 'Unexpected catalogue fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
