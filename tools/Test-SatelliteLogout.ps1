[CmdletBinding()]
param([string]$RepoRoot,[string]$HostSource,[string]$HeaderSource)
$ErrorActionPreference='Stop'
$repo=if($RepoRoot){(Resolve-Path -LiteralPath $RepoRoot).Path}else{Split-Path $PSScriptRoot -Parent}
$hostPath=if($HostSource){(Resolve-Path -LiteralPath $HostSource).Path}else{Join-Path $repo 'src/shared/SatelliteRtsHost.cpp'}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-satellite-logout-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    if($HeaderSource){Copy-Item -LiteralPath $HeaderSource -Destination (Join-Path $work 'SatelliteRts.h')}
    $text=[IO.File]::ReadAllText($hostPath)
    $constants=[regex]::Matches($text,'(?m)^constexpr DWORD kRva\w+\s*=.*?;') | ForEach-Object Value
    $signatures=[regex]::Matches($text,'(?ms)^constexpr unsigned char k\w+\[\d*\]\s*=\s*\{.*?\};') | ForEach-Object Value
    $bodies=foreach($name in @('SatelliteControlEvent','InstallHooks','RemoveHooks')){
        $match=[regex]::Match($text,'(?s)void (?:__cdecl )?'+$name+'\(.*?\n\}')
        if($match.Success){$match.Value}elseif($name -ne 'SatelliteControlEvent'){throw "Missing production $name"}
    }
    foreach($name in @('PushViewRequest','EnterSatellite','ExitSatellite')){
        $match=[regex]::Match($text,'(?s)bool '+$name+'\(.*?\n\}')
        if(-not $match.Success){throw "Missing production $name"}
        $bodies+= $match.Value
    }
    foreach($name in @('NoteSatelliteLogout','ApplySatelliteExitFallback')){
        $match=[regex]::Match($text,'(?s)void '+$name+'\(.*?\n\}')
        if(-not $match.Success){throw "Missing production $name"}
        $bodies+=$match.Value
    }
    [IO.File]::WriteAllText((Join-Path $work 'satellite_logout_impl.inc'),(($constants+$signatures+$bodies) -join "`n"),[Text.UTF8Encoding]::new($false))
    $fixture=Join-Path $PSScriptRoot 'SatelliteLogoutTests.cpp'
    if(-not (Test-Path -LiteralPath $fixture)){$fixture=Join-Path $PSScriptRoot 'tests/SatelliteLogoutTests.cpp'}
    $capture=Join-Path (Split-Path $repo -Parent) '.freebuff/public-port-185/public-2.0.185-live.exe'
    if(Test-Path -LiteralPath $capture){
        $bytes=[IO.File]::ReadAllBytes($capture);$pe=[BitConverter]::ToInt32($bytes,0x3c)
        $sections=$pe+24+[BitConverter]::ToUInt16($bytes,$pe+20);$offset=-1
        for($i=0;$i -lt [BitConverter]::ToUInt16($bytes,$pe+6);$i++){
            $section=$sections+$i*40;$rva=[BitConverter]::ToUInt32($bytes,$section+12)
            $size=[Math]::Max([BitConverter]::ToUInt32($bytes,$section+8),[BitConverter]::ToUInt32($bytes,$section+16))
            if(0x1b2455 -ge $rva -and 0x1b2455 -lt $rva+$size){$offset=[BitConverter]::ToUInt32($bytes,$section+20)+0x1b2455-$rva;break}
        }
        $body=[regex]::Match([IO.File]::ReadAllText($fixture),'(?s)const unsigned char native\[\]=\{(.*?)\};').Groups[1].Value
        $expected=@([regex]::Matches($body,'0x[0-9a-fA-F]+') | ForEach-Object {[Convert]::ToByte($_.Value.Substring(2),16)})
        if($offset -lt 0 -or $expected.Count -ne 31){throw 'Native Logout body fixture unavailable.'}
        for($i=0;$i -lt $expected.Count;$i++){if($bytes[$offset+$i] -ne $expected[$i]){throw "Native Logout body differs at byte $i"}}
        Write-Output 'PASS: all 31 Logout scope handler bytes match the public185 capture'
        $nativeViews=[IO.File]::ReadAllText((Join-Path $PSScriptRoot 'tests/SatelliteViewNative.h'))
        $viewBytes=0
        foreach($function in @(@('ViewConsumer',0x116f91),@('ViewAdd',0x117585),@('ViewRemove',0x1175c4))){
            $body=[regex]::Match($nativeViews,'(?s)unsigned char '+$function[0]+'\[\] = \{(.*?)\};').Groups[1].Value
            $expected=@([regex]::Matches($body,'0x[0-9a-fA-F]+')|ForEach-Object {[Convert]::ToByte($_.Value.Substring(2),16)})
            $offset=-1
            for($i=0;$i-lt[BitConverter]::ToUInt16($bytes,$pe+6);$i++){
                $section=$sections+$i*40;$rva=[BitConverter]::ToUInt32($bytes,$section+12)
                $size=[Math]::Max([BitConverter]::ToUInt32($bytes,$section+8),[BitConverter]::ToUInt32($bytes,$section+16))
                if($function[1]-ge$rva-and$function[1]-lt$rva+$size){$offset=[BitConverter]::ToUInt32($bytes,$section+20)+$function[1]-$rva;break}
            }
            if($offset-lt0-or$expected.Count-eq0){throw 'Native view fixture unavailable'}
            for($i=0;$i-lt$expected.Count;$i++){if($bytes[$offset+$i]-ne$expected[$i]){throw ('Native view body differs: '+$function[0]+' byte '+$i)}}
            $viewBytes+=$expected.Count
        }
        Write-Output "PASS: all $viewBytes native priority-stack consumer/add/remove bytes match public185"
    }else{Write-Output 'NOT RUN: captured native Logout body comparison (capture absent)'}
    $vcvars=$env:VCVARS
    if(-not $vcvars){$vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe';$vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath;$vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'}
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')){
        $exe=Join-Path $work 'logout.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/logout.obj`" `"$fixture`" user32.lib`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'Satellite Logout fixture did not compile.'}
        & $exe
        if($LASTEXITCODE){throw 'Satellite Logout fixture failed.'}
    }
}finally{
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-satellite-logout-*'){throw 'Unexpected Logout fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
