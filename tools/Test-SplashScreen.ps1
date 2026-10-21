<# Executes the production splash screen rotation (src/shared/SplashScreen.cpp):
   a random splash screen, never the last one, written whole as the profile's
   addon\VRV Splash\intro.dds. With built splash screens (build\splash, from
   New-SplashScreens.ps1) also checks them: 1920x1080 BC7 sRGB, one each. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
$vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vcvars=$env:VCVARS
if(-not $vcvars) { $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath; $vcvars=Join-Path $vs 'VC\Auxiliary\Build\vcvars32.bat' }
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-splash-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    foreach($name in 'SplashScreen.cpp','SplashScreen.h') { Copy-Item -LiteralPath (Join-Path $repo "src/shared/$name") -Destination $work }
    # The engine and the log are the fixture's own.
    foreach($name in 'ScriptUtils.h','VrvLog.h') { [IO.File]::WriteAllText((Join-Path $work $name),"#pragma once`r`n",[Text.Encoding]::ASCII) }
    $fixture=Join-Path $PSScriptRoot 'tests/SplashScreenTests.cpp'
    $exe=Join-Path $work 'splash.exe'; $runner=Join-Path $work 'build.cmd'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /MT /I`"$work`" /Fe:`"$exe`" /Fo:`"$work\splash.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) { throw 'Splash screen fixture did not compile.' }
    & $exe
    if($LASTEXITCODE) { throw 'Splash screen fixture failed.' }
    # Every DLL rotates it at mission start.
    $base=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/DllBase.cpp'))
    if(-not $base.Contains('RotateSplashScreen();')) { throw 'DllBase.cpp no longer rotates the splash screen.' }
    $build=[IO.File]::ReadAllText((Join-Path $repo 'build.cmd'))
    if(([regex]::Matches($build,'shared\\DllBase\.cpp shared\\SplashScreen\.cpp')).Count -ne 5) { throw 'Every DLL must build SplashScreen.cpp beside DllBase.cpp.' }
    $built=Join-Path $repo 'build/splash'
    if(Test-Path -LiteralPath $built) {
        $files=@(Get-ChildItem -LiteralPath $built -File -Filter '*.dds')
        $sources=@(Get-ChildItem -LiteralPath (Join-Path $repo 'splashscreen') -File | Where-Object { $_.Extension -match '^\.(png|jpe?g)$' })
        if($files.Count -ne $sources.Count+1) { throw "build\splash has $($files.Count) DDS for $($sources.Count) splash screens (and intro.dds)." }
        foreach($file in $files) {
            $bytes=[IO.File]::ReadAllBytes($file.FullName)
            if($bytes.Length -ne 2073748 -or [BitConverter]::ToUInt32($bytes,128) -ne 99 -or [BitConverter]::ToUInt32($bytes,16) -ne 1920 -or [BitConverter]::ToUInt32($bytes,12) -ne 1080) {
                throw "$($file.Name) is not a 1920x1080 BC7 sRGB splash screen."
            }
        }
        if(-not [Linq.Enumerable]::SequenceEqual([IO.File]::ReadAllBytes((Join-Path $built 'intro.dds')),[IO.File]::ReadAllBytes((Join-Path $built 'vrv_splash01.dds')))) {
            throw 'intro.dds of the first start must be the first splash screen.'
        }
        Write-Host "PASS: $($files.Count) built splash screens are 1920x1080 BC7 sRGB."
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-splash-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
