[CmdletBinding()]
param([string]$HostSource)
$ErrorActionPreference='Stop'
& python (Join-Path $PSScriptRoot 'tests/AnnouncerAssetsTests.py')
if($LASTEXITCODE){throw 'Announcer asset conversion checks failed.'}
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-announcer-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    if(-not $HostSource){$HostSource=Join-Path $repo 'src/shared/AnnouncerHost.cpp'}
    $source=[IO.File]::ReadAllText($HostSource)
    $implementation=''
    foreach($signature in @('void Stop(', 'void EvidenceReset(', 'bool Inspect(', 'void DefaultMapping(', 'uint64_t Lifetime(', 'Actor Participant(', 'void ObjectAdded(', 'void ObjectRemoved(', 'void PlayerAdded(', 'void PlayerRemoved(', 'const Voice *VoiceFor(', 'bool Presentable(', 'void Enqueue(', 'void SyncRoster(', 'void ObserveKill(', 'void ObserveResult(', 'void Pump(', 'std::vector<Row> Rows(', 'std::string Command(', 'std::string Panel(', 'void Click(')) {
        if($signature -in @('const Voice *VoiceFor(', 'bool Presentable(', 'void Enqueue(') -and -not $source.Contains($signature)){continue}
        $start=$source.IndexOf($signature);if($start -lt 0){throw "Missing production function $signature"}
        $open=$source.IndexOf('{',$start);$depth=1;$end=$open+1
        while($end -lt $source.Length -and $depth -gt 0){if($source[$end] -eq '{'){$depth++};if($source[$end] -eq '}'){$depth--};$end++}
        if($depth){throw 'Unclosed production function'}
        $implementation+=$source.Substring($start,$end-$start)+"`r`n"
    }
    [IO.File]::WriteAllText((Join-Path $work 'announcer_host_impl.inc'),$implementation,[Text.UTF8Encoding]::new($false))
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    foreach($fixture in @('AnnouncerTests.cpp','AnnouncerHostTests.cpp')) {
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        $runner=Join-Path $work 'build.cmd';$exe=Join-Path $work 'announcer.exe'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$repo/src/shared`" /I`"$work`" /Fe:`"$exe`" /Fo:`"$work/announcer.obj`" `"$PSScriptRoot/tests/$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'Announcer fixture compile failed.'}
        & $exe
        if($LASTEXITCODE){throw 'Announcer fixture failed.'}
    }
    }
}finally{
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-announcer-*'){throw 'Unexpected announcer fixture path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
