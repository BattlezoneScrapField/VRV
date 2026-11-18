<# Round-trip actual PNG pixels, WAV samples, camera timeline and capture transactions. #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$TestSource,[switch]$AudioProbe,[string]$AeFixture,[string]$FrameLayersHeader,[string]$ExrHeader,[switch]$ExrProbe,[string]$Zlib,[string]$ExrFixture,[string]$HdrFixture,[string]$HdrSessionFixture,
    [ValidateSet('Both','Debug','Release')][string]$Configuration='Both')
$ErrorActionPreference='Stop'
$repo=if($SourceRoot){(Resolve-Path -LiteralPath $SourceRoot).Path}else{Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-frame-export-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars){
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared=Join-Path $repo 'src/shared';$fixture=Join-Path $PSScriptRoot 'tests/VideoFrameExportTests.cpp';$slots=Join-Path $PSScriptRoot 'tests/VideoFrameContextSlotsTests.cpp'
    if($TestSource){$fixture=(Resolve-Path -LiteralPath $TestSource).Path}
    $preimageInclude=''
    if($FrameLayersHeader){Copy-Item -LiteralPath (Resolve-Path -LiteralPath $FrameLayersHeader).Path -Destination (Join-Path $work 'EngineFrameLayers.h');$preimageInclude='/I"'+$work+'" '}
    if($ExrHeader){Copy-Item -LiteralPath (Resolve-Path -LiteralPath $ExrHeader).Path -Destination (Join-Path $work 'VideoFrameExr.h');$preimageInclude='/I"'+$work+'" '}
    $runner=Join-Path $work 'build.cmd';$exe=Join-Path $work 'frames.exe'
    $variants=switch($Configuration){'Debug'{@('/Od /MTd /D _DEBUG')};'Release'{@('/O2 /Oy- /MT /D NDEBUG')};default{@('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')}}
    foreach($optimization in $variants) {
        Write-Output "Video frame export: $optimization"
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /c /W4 /WX /std:c++17 $optimization /I`"$shared`" /Fo:`"$work\slots.obj`" `"$slots`" || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $optimization $preimageInclude/I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\frames.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'Video frame export fixture did not compile.'}
        $fixtureArgs=@((Join-Path $work ([guid]::NewGuid().ToString('N'))))
        if($AudioProbe){$fixtureArgs+='--probe-audio'}
        if($AeFixture){$fixtureArgs+='--ae-fixture';$fixtureArgs+=(Join-Path $AeFixture $(if($optimization -like '/Od *'){'Debug'}else{'Release'}))}
        if($Zlib){$fixtureArgs+='--zlib';$fixtureArgs+=(Resolve-Path -LiteralPath $Zlib).Path}
        $exrFolder=if($ExrFixture){Join-Path $ExrFixture $(if($optimization -like '/Od *'){'Debug'}else{'Release'})}else{Join-Path $fixtureArgs[0] 'exr'}
        if($ExrFixture){$fixtureArgs+='--exr-fixture';$fixtureArgs+=$exrFolder}
        if($HdrFixture){$fixtureArgs+='--hdr-fixture';$fixtureArgs+=(Join-Path $HdrFixture $(if($optimization -like '/Od *'){'Debug'}else{'Release'}))}
        if($HdrSessionFixture){$fixtureArgs+='--hdr-session-fixture';$fixtureArgs+=(Join-Path $HdrSessionFixture $(if($optimization -like '/Od *'){'Debug'}else{'Release'}))}
        & $exe @fixtureArgs
        if($LASTEXITCODE){throw "Video frame export fixture failed ($optimization), exit $LASTEXITCODE."}
        if($ExrProbe){& python (Join-Path $PSScriptRoot 'tests/VideoFrameExrDecode.py') $exrFolder;if($LASTEXITCODE){throw 'Independent HDR decode failed.'}}
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-frame-export-*'){throw 'Unexpected frame export fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
