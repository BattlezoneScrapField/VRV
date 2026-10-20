<# Test the native runtime cache with actual Windows file leases and a killed writer. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-runtime-session-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $exe=Join-Path $work 'sessions.exe';$runner=Join-Path $work 'build.cmd'
    $shared=Join-Path $repo 'src/shared';$fixture=Join-Path $PSScriptRoot 'tests/RuntimeSessionTests.cpp'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /MT /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\sessions.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'Runtime session fixture did not compile.'}
    $tree=Join-Path $work ('Profile '+[char]0x00F5+'/Runtime')
    $outside=Join-Path $work 'outside'
    New-Item -ItemType Directory -Path $tree,$outside | Out-Null
    [IO.File]::WriteAllText((Join-Path $outside 'unit.odf'),'outside sentinel')
    [IO.File]::WriteAllText((Join-Path $outside 'vrv_session.manifest'),"VRV runtime session 1`nunit.odf`n")
    New-Item -ItemType Junction -Path (Join-Path $tree 'Session-999-2-1') -Target $outside | Out-Null
    New-Item -ItemType Junction -Path (Join-Path $tree 'linked-root') -Target $outside | Out-Null
    & $exe $tree
    if($LASTEXITCODE) {throw 'Runtime session fixture failed.'}
    if([IO.File]::ReadAllText((Join-Path $outside 'unit.odf')) -cne 'outside sentinel') {throw 'Cleanup traversed a junction.'}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-runtime-session-*') {throw 'Unexpected runtime session fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
