# Generated publisher outputs only. Call while holding .workshop-release.lock.
function Assert-VrvPublisherTree([string]$DistRoot,[string]$Path,[ValidateSet('staging','archive')][string]$Kind) {
    $dist=[IO.Path]::GetFullPath($DistRoot).TrimEnd('\')
    $full=[IO.Path]::GetFullPath($Path).TrimEnd('\')
    $container=Join-Path $dist $Kind
    $pattern=if($Kind -eq 'staging') {'^Publisher-[a-f0-9]{32}$'} else {'^Publisher-\d{8}-\d{6}-[a-f0-9]{32}$'}
    if((Split-Path $full -Parent) -ine $container -or (Split-Path $full -Leaf) -cnotmatch $pattern) {
        throw "Refusing non-publisher output: $full"
    }
    foreach($root in @($dist,$container,$full)) {
        if((Test-Path -LiteralPath $root) -and ((Get-Item -LiteralPath $root -Force).Attributes -band [IO.FileAttributes]::ReparsePoint)) {
            throw "Refusing linked publisher output: $root"
        }
    }
    if(Test-Path -LiteralPath $full) {
        foreach($entry in Get-ChildItem -LiteralPath $full -Force -Recurse) {
            if($entry.Attributes -band [IO.FileAttributes]::ReparsePoint) {throw "Refusing linked publisher output: $($entry.FullName)"}
        }
    }
    return $full
}
function Remove-VrvPublisherStage([string]$DistRoot,[string]$Stage) {
    $full=Assert-VrvPublisherTree $DistRoot $Stage 'staging'
    if(Test-Path -LiteralPath $full) {Remove-Item -LiteralPath $full -Recurse -Force}
}
function Clear-VrvPublisherStaging([string]$DistRoot,[string]$Except) {
    $container=Join-Path ([IO.Path]::GetFullPath($DistRoot)) 'staging'
    if(-not (Test-Path -LiteralPath $container)) {return}
    if((Get-Item -LiteralPath $container -Force).Attributes -band [IO.FileAttributes]::ReparsePoint) {throw "Refusing linked staging: $container"}
    $remove=@(Get-ChildItem -LiteralPath $container -Directory -Force | Where-Object {
        $_.Name -cmatch '^Publisher-[a-f0-9]{32}$' -and $_.FullName -ine $Except
    } | ForEach-Object {Assert-VrvPublisherTree $DistRoot $_.FullName 'staging'})
    foreach($full in $remove) {Remove-Item -LiteralPath $full -Recurse -Force}
}
function Limit-VrvPublisherArchives([string]$DistRoot,[string]$Keep) {
    $container=Join-Path ([IO.Path]::GetFullPath($DistRoot)) 'archive'
    if(-not (Test-Path -LiteralPath $container)) {return}
    if((Get-Item -LiteralPath $container -Force).Attributes -band [IO.FileAttributes]::ReparsePoint) {throw "Refusing linked archive: $container"}
    $archives=@(Get-ChildItem -LiteralPath $container -Directory -Force | Where-Object {
        $_.Name -cmatch '^Publisher-\d{8}-\d{6}-[a-f0-9]{32}$'
    } | Sort-Object Name -Descending)
    if($Keep) {$Keep=Assert-VrvPublisherTree $DistRoot $Keep 'archive'}
    elseif($archives.Count) {$Keep=$archives[0].FullName}
    # Validate the entire deletion plan before removing its first directory.
    $remove=@($archives | Where-Object {$_.FullName -ine $Keep} | ForEach-Object {
        Assert-VrvPublisherTree $DistRoot $_.FullName 'archive'
    })
    foreach($full in $remove) {Remove-Item -LiteralPath $full -Recurse -Force}
}
