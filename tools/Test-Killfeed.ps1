[CmdletBinding()]
param([string]$HostSource,[string]$UiSource,[string]$CoreSource,[string]$DeathSource,
    [ValidateSet('All','Debug','Release')][string]$Configuration='All',
    # Host: only the production host fixture (KillfeedHostTests.cpp), e.g. against older sources.
    [ValidateSet('All','Host')][string]$Suite='All',
    [string]$Game=$(if($env:BZCC_DIR){$env:BZCC_DIR}else{'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R'}))
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-killfeed-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    # Verify the baked source samples against the owner's unchanged PNG.
    Add-Type -AssemblyName System.Drawing
    $deathAsset=Join-Path $repo 'media/dead1.png'
    $deathHeader=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/KillfeedDeath.h'))
    $deathBody=[regex]::Match($deathHeader,'(?s)DeathIntensity\[32\*16\]=\{(.*?)\};').Groups[1].Value
    $deathBytes=@([regex]::Matches($deathBody,'0x[0-9a-fA-F]{2}')|ForEach-Object {[Convert]::ToByte($_.Value.Substring(2),16)})
    $deathImage=[Drawing.Bitmap]::FromFile($deathAsset)
    try {
        if($deathImage.Width -ne 32 -or $deathImage.Height -ne 16 -or $deathBytes.Count -ne 512){throw 'Death skull source dimensions differ'}
        for($y=0;$y -lt 16;$y++){for($x=0;$x -lt 32;$x++){$pixel=$deathImage.GetPixel($x,$y);if($pixel.R -ne $deathBytes[$y*32+$x] -or $pixel.R -ne $pixel.G -or $pixel.R -ne $pixel.B){throw 'Baked death skull differs from supplied source pixels'}}}
        $deathHasher=[Security.Cryptography.SHA256]::Create()
        try {$deathHash=([BitConverter]::ToString($deathHasher.ComputeHash([IO.File]::ReadAllBytes($deathAsset)))).Replace('-','').ToLowerInvariant()}
        finally {$deathHasher.Dispose()}
        if(-not $deathHeader.Contains($deathHash)){throw 'Death skull source receipt hash differs'}
    }finally{$deathImage.Dispose()}
    Write-Output 'PASS: all 512 supplied death skull pixels match the untouched PNG'
    $hostPath=if($HostSource){(Resolve-Path -LiteralPath $HostSource).Path}else{Join-Path $repo 'src/shared/KillfeedHost.cpp'}
    foreach($header in @(@('KillfeedUi.h',$UiSource),@('Killfeed.h',$CoreSource),@('KillfeedDeath.h',$DeathSource))){
        $source=if($header[1]){(Resolve-Path -LiteralPath $header[1]).Path}else{Join-Path $repo ('src/shared/'+$header[0])}
        Copy-Item -LiteralPath $source -Destination (Join-Path $work $header[0])
    }
    Copy-Item -LiteralPath (Join-Path $repo 'src/shared/KillfeedReticle.h') -Destination $work
    $hostText=[IO.File]::ReadAllText($hostPath)
    $hostText=[regex]::Replace($hostText,'(?m)^#include [<"](?:ScriptUtils\.h|MapUtils\.h|ProfilePath\.h)[>"]\r?\n','')
    $mapUtils=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/MapUtils.h'))
    $clean=[regex]::Match($mapUtils,'(?ms)^inline void CleanODFName\(.*?^\}').Value
    if(-not $clean){throw 'Missing production native ODF normalizer'}
    $hostText=$clean+"`n"+$hostText
    [IO.File]::WriteAllText((Join-Path $work 'killfeed_host_impl.inc'),$hostText,[Text.UTF8Encoding]::new($false))
    $vcvars=$env:VCVARS
    if(-not $vcvars){$vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe';$vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath;$vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'}
    $capture=Join-Path (Split-Path $repo -Parent) '.freebuff/public-port-185/public-2.0.185-live.exe'
    if(Test-Path -LiteralPath $capture){
        $bytes=[IO.File]::ReadAllBytes($capture);$pe=[BitConverter]::ToInt32($bytes,0x3c)
        $sections=$pe+24+[BitConverter]::ToUInt16($bytes,$pe+20);$offset=-1
        for($i=0;$i -lt [BitConverter]::ToUInt16($bytes,$pe+6);$i++){
            $section=$sections+$i*40;$rva=[BitConverter]::ToUInt32($bytes,$section+12)
            $size=[Math]::Max([BitConverter]::ToUInt32($bytes,$section+8),[BitConverter]::ToUInt32($bytes,$section+16))
            if(0x31de03 -ge $rva -and 0x31de03 -lt $rva+$size){$offset=[BitConverter]::ToUInt32($bytes,$section+20)+0x31de03-$rva;break}
        }
        $header=[IO.File]::ReadAllText((Join-Path $PSScriptRoot 'tests/KillfeedImageNative.h'))
        $body=[regex]::Match($header,'(?s)unsigned char KillfeedImageDraw\[\] = \{(.*?)\};').Groups[1].Value
        $expected=@([regex]::Matches($body,'0x[0-9a-fA-F]+')|ForEach-Object {[Convert]::ToByte($_.Value.Substring(2),16)})
        if($offset -lt 0 -or $expected.Count -ne 2049){throw 'Native Killfeed image body fixture unavailable'}
        for($i=0;$i -lt $expected.Count;$i++){if($bytes[$offset+$i] -ne $expected[$i]){throw "Native Killfeed image body differs at byte $i"}}
        Write-Output 'PASS: all 2049 native image draw bytes match the public185 capture'
    }else{Write-Output 'NOT RUN: native image capture comparison (capture absent)'}
    $fixtures=if($Suite -eq 'Host'){@('KillfeedHostTests.cpp')}else{@('KillfeedImageNativeTests.cpp','KillfeedTests.cpp','KillfeedHostTests.cpp')}
    foreach($fixture in $fixtures) {
        $configFlags=switch($Configuration){'Debug'{@('/Od /MTd /D _DEBUG')}'Release'{@('/O2 /Oy- /MT /D NDEBUG')}default{@('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')}}
        foreach($flags in $configFlags){
            $exe=Join-Path $work 'killfeed.exe';$runner=Join-Path $work 'build.cmd'
            [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/killfeed.obj`" `"$PSScriptRoot/tests/$fixture`"`r`n",[Text.Encoding]::ASCII)
            & $env:ComSpec /d /c $runner
            if($LASTEXITCODE){throw "Killfeed fixture compile failed: $fixture"}
            $table=Join-Path $Game 'bz2r_res/interface/sprite.stb'
            if(-not(Test-Path -LiteralPath $table)){$table=''}
            & $exe (Join-Path $repo 'mod/Data/Config/vrv_killfeed_icons.txt') $table
            if($LASTEXITCODE){throw "Killfeed fixture failed: $fixture"}
        }
    }
    $nativeHud=Join-Path $Game 'bz2r_res/baked/HUD'
    if(-not (Test-Path -LiteralPath (Join-Path $nativeHud 'icons')) -and (Test-Path -LiteralPath 'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R\bz2r_res\baked\HUD\icons')){
        $nativeHud='V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R\bz2r_res\baked\HUD'
    }
    if((Test-Path -LiteralPath $nativeHud) -and (Test-Path -LiteralPath (Join-Path $nativeHud 'icons'))){
        $nativeIcons=0
        foreach($line in Get-Content -LiteralPath (Join-Path $repo 'mod/Data/Config/vrv_killfeed_icons.txt')){
            if(-not $line.Trim() -or $line.TrimStart().StartsWith('#')){continue}
            $parts=$line.Trim() -split '\s+'
            if($parts.Count -ne 2 -or $parts[0] -notmatch '^(craft|weapon|category)\.[a-z0-9_-]+$' -or $parts[1] -notmatch '^[a-z0-9_-]+$'){throw "Invalid native icon catalog row: $line"}
            $folder=if($parts[1].StartsWith('hp_')){'hp'}else{'icons'}
            $asset=Join-Path $nativeHud ($folder+'/'+$parts[1]+'.dds')
            if(-not (Test-Path -LiteralPath $asset)){throw "Missing referenced native asset: $asset"}
            $dds=[IO.File]::ReadAllBytes($asset)
            if($dds.Length -lt 148 -or [Text.Encoding]::ASCII.GetString($dds,0,4) -ne 'DDS ' -or [BitConverter]::ToUInt32($dds,12) -lt 1 -or [BitConverter]::ToUInt32($dds,16) -lt 1){throw "Invalid native DDS: $asset"}
            $nativeIcons++
        }
        Write-Output "PASS: $nativeIcons referenced native DDS icon assets exist and have readable headers"
    }else{Write-Output 'NOT RUN: local native DDS resource validation (game assets absent)'}
}finally{
    $resolvedWork=[IO.Path]::GetFullPath($work)
    if((Split-Path $resolvedWork -Parent) -ine $tempRoot -or (Split-Path $resolvedWork -Leaf) -notlike 'VRV-killfeed-*'){throw 'Unexpected Killfeed fixture cleanup path.'}
    Remove-Item -LiteralPath $resolvedWork -Recurse -Force
}
