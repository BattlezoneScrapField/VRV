<# Generate SDK shader bytecode without shipping a runtime shader compiler. #>
[CmdletBinding()]
param([switch]$Check)
$ErrorActionPreference='Stop'
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-depth-shaders-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars){
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $runner=Join-Path $work 'build.cmd';$exe=Join-Path $work 'generate.exe';$source=Join-Path $PSScriptRoot 'Generate-VideoDepthShaders.cpp'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /O2 /MT /Fe:`"$exe`" /Fo:`"$work\generate.obj`" `"$source`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE){throw 'Depth shader generator did not compile.'}
    $generated=Join-Path $work 'VideoFrameDepthShaders.h'; & $exe $generated
    if($LASTEXITCODE){throw 'Depth shaders did not compile.'}
    $target=Join-Path (Split-Path $PSScriptRoot -Parent) 'src/shared/VideoFrameDepthShaders.h'
    if($Check){if(-not (Test-Path -LiteralPath $target) -or (Get-FileHash -LiteralPath $generated).Hash -ne (Get-FileHash -LiteralPath $target).Hash){throw 'Depth shader bytecode differs; regenerate with this SDK compiler.'}}
    else{Copy-Item -LiteralPath $generated -Destination $target}
    Write-Output 'Depth shader bytecode: PASS'
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-depth-shaders-*'){throw 'Unexpected depth shader cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
