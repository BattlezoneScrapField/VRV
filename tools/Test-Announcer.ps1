[CmdletBinding()]
param([string]$HostSource,[string]$CoreSource)
$ErrorActionPreference='Stop'
& python (Join-Path $PSScriptRoot 'tests/AnnouncerAssetsTests.py')
if($LASTEXITCODE){throw 'Announcer asset conversion checks failed.'}
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-announcer-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    if($CoreSource){Copy-Item -LiteralPath $CoreSource -Destination (Join-Path $work 'Announcer.h')}
    if(-not $HostSource){$HostSource=Join-Path $repo 'src/shared/AnnouncerHost.cpp'}
    $source=[IO.File]::ReadAllText($HostSource)
    # T-670: the defaults are On, so an unreadable settings file has to say Off itself.
    if(-not $source.Contains('else if(!Load(text,s.config)){s.config.enabled=false;')){throw 'An invalid settings file must leave the announcer OFF.'}
    # Braces inside generated CFG strings are data, not C++ scope. Mask
    # literals/comments without changing offsets before extracting bodies.
    $lexical=[regex]::Replace($source, '(?s)/\*.*?\*/|//[^\r\n]*|"(?:\\.|[^"\\])*"|''(?:\\.|[^''\\])*''',
        [Text.RegularExpressions.MatchEvaluator]{param($m) ' ' * $m.Length})
    $implementation=''
    foreach($signature in @('void Stop(', 'void EvidenceReset(', 'bool Inspect(', 'void DefaultMapping(', 'uint64_t Lifetime(', 'Actor Participant(', 'void RememberSource(', 'void RefreshCredits(', 'void ObjectAdded(', 'void ObjectRemoved(', 'void PlayerAdded(', 'void PlayerRemoved(', 'const Voice *VoiceFor(', 'bool Presentable(', 'void Enqueue(', 'void SyncRoster(', 'void ObserveBail(', 'bool KillEvent(', 'void PublishUnreported(int h)', 'void ObserveKill(', 'void ObserveResult(', 'void Pump(', 'const char *HelpOf(', 'std::vector<Row> Rows(', 'void Refresh(', 'std::string Command(', 'std::string Panel(', 'void Click(', 'void Changed(', 'void Action(')) {
        if($signature -in @('const Voice *VoiceFor(', 'bool Presentable(', 'void Enqueue(', 'void Changed(', 'void Action(') -and -not $source.Contains($signature)){continue}
        $start=$source.IndexOf($signature);if($start -lt 0){throw "Missing production function $signature"}
        $open=$source.IndexOf('{',$start);$depth=1;$end=$open+1
        while($end -lt $source.Length -and $depth -gt 0){if($lexical[$end] -eq '{'){$depth++};if($lexical[$end] -eq '}'){$depth--};$end++}
        if($depth){throw 'Unclosed production function'}
        $implementation+=$source.Substring($start,$end-$start)+"`r`n"
    }
    $resetSignature='void ResetDefaults('
    if($source.Contains($resetSignature)){
        $start=$source.IndexOf($resetSignature);$open=$source.IndexOf('{',$start);$depth=1;$end=$open+1
        while($end -lt $source.Length -and $depth -gt 0){if($lexical[$end] -eq '{'){$depth++};if($lexical[$end] -eq '}'){$depth--};$end++}
        if($depth){throw 'Unclosed production ResetDefaults function'}
        $implementation+=$source.Substring($start,$end-$start)+"`r`n"
    }
    $armedSignature='bool ArmedTarget('
    if($source.Contains($armedSignature)){
        $start=$source.IndexOf($armedSignature);$open=$source.IndexOf('{',$start);$depth=1;$end=$open+1
        while($end -lt $source.Length -and $depth -gt 0){if($lexical[$end] -eq '{'){$depth++};if($lexical[$end] -eq '}'){$depth--};$end++}
        if($depth){throw 'Unclosed production ArmedTarget function'}
        $implementation=$source.Substring($start,$end-$start)+"`r`n"+$implementation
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
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/announcer.obj`" `"$PSScriptRoot/tests/$fixture`"`r`n",[Text.Encoding]::ASCII)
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
