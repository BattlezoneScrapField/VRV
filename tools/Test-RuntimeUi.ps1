<# Execute the production native UI loader with local/network resource fixtures. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-runtime-ui-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $text=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/WorkshopBootstrap.cpp'))
    $implementation=''
    $signatures=@('bool UseKillfeedFiles(','void EnsureWorkshopRuntimeUi()','void ReleaseWorkshopRuntimeData()')
    if($text.Contains('static std::string PresentationMount(')){$signatures=@('static std::string PresentationMount(')+$signatures}
    if(-not ($text.Contains('MountPresentationFiles(killfeedFiles,"killfeed",files,cfg,generation,true)') -or ($text.Contains('MountAccumulatingFiles(killfeedFiles,"killfeed",files,cfg)') -and $text.Contains('session.AdoptFiles(names)')))){throw 'Killfeed cache requires its previous resource indexes to remain reachable.'}
    if($text.Contains('void DropPresentation(')){$signatures=@('void DropPresentation(')+$signatures}
    foreach($signature in $signatures) {
        $start=$text.IndexOf($signature)
        if($start -lt 0) { throw "Native lifecycle method not found: $signature" }
        $open=$text.IndexOf('{',$start); $depth=1; $end=$open+1
        while($end -lt $text.Length -and $depth -gt 0) { if($text[$end] -eq '{') {$depth++}; if($text[$end] -eq '}') {$depth--}; $end++ }
        if($depth -ne 0) {throw 'Unclosed native lifecycle method.'}
        $implementation+=$text.Substring($start,$end-$start)+"`r`n"
    }
    [IO.File]::WriteAllText((Join-Path $work 'runtime_ui_impl.inc'),$implementation,[Text.UTF8Encoding]::new($false))
    $vcvars=$env:VCVARS
    if(-not $vcvars) { $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'; $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath; $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat' }
    $exe=Join-Path $work 'ui.exe'; $runner=Join-Path $work 'build.cmd'; $fixture=Join-Path $PSScriptRoot 'tests/RuntimeUiTests.cpp'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /MT /I`"$work`" /Fe:`"$exe`" /Fo:`"$work\ui.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'Native UI fixture did not compile.'}
    & $exe
    if($LASTEXITCODE) {throw 'Native UI fixture failed.'}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-runtime-ui-*') {throw 'Unexpected native UI fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
