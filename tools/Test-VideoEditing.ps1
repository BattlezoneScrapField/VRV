<# Exercise video settings, camera math, continuous solo clock and actual x86 HUD gates. #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$HostSource)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-video-editing-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $exe=Join-Path $work 'messages.exe'; $runner=Join-Path $work 'build.cmd'
    $shared=Join-Path $repo 'src/shared'; $fixture=Join-Path $PSScriptRoot 'tests/VideoEditingTests.cpp'
    if(-not $HostSource){$HostSource=Join-Path $shared 'VideoEditingHost.cpp'}
    $hostText=[IO.File]::ReadAllText($HostSource)
    $bodies=@()
    foreach($boundary in @(@('void ActionAt(int action)', 'void Change('),@('void Change(', 'void BoardPod('),@('void Pressed(int code)', 'void CaptureBinding('),@('void __cdecl Clock(', 'void SetFov('),@('void __cdecl Pose(', '} // namespace'))) {
        $start=$hostText.IndexOf($boundary[0]);$end=$hostText.IndexOf($boundary[1],$start)
        if($start -lt 0 -or $end -le $start){throw "Missing production host body: $($boundary[0])"}
        $bodies+=$hostText.Substring($start,$end-$start)
    }
    [IO.File]::WriteAllText((Join-Path $work 'video_host_impl.inc'),($bodies -join "`r`n"))
    foreach($optimization in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        Write-Output "Video editor: $optimization"
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $optimization /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\messages.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Video editor fixture did not compile.'}
        & $exe
        if($LASTEXITCODE) {throw "Video editor fixture failed ($optimization)."}
        $hostFixture=Join-Path $PSScriptRoot 'tests/VideoEditingHostTests.cpp'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $optimization /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\host.obj`" `"$hostFixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Video camera host fixture did not compile.'}
        & $exe
        if($LASTEXITCODE) {throw "Video camera host fixture failed ($optimization)."}
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-video-editing-*') {throw 'Unexpected video fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
