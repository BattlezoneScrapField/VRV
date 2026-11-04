[CmdletBinding()]
param([string]$HostSource,[ValidateSet('All','Debug','Release')][string]$Configuration='All')
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
if(-not $HostSource){$HostSource=Join-Path $repo 'src/shared/CrosshairHost.cpp'}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-crosshair-source-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
 $source=[IO.File]::ReadAllText($HostSource)
 $lexical=[regex]::Replace($source,'(?s)/\*.*?\*/|//[^\r\n]*|"(?:\\.|[^"\\])*"|''(?:\\.|[^''\\])*''',[Text.RegularExpressions.MatchEvaluator]{param($m)' '*$m.Length})
 $out=''
 foreach($signature in @('bool InstalledReticle(','bool ReticleSheet(')){
  $start=$source.IndexOf($signature)
  if($start -lt 0){if($signature -eq 'bool InstalledReticle('){continue};throw "Missing production function $signature"}
  $open=$lexical.IndexOf('{',$start);$depth=1;$end=$open+1
  while($end -lt $source.Length -and $depth){if($lexical[$end] -eq '{'){$depth++};if($lexical[$end] -eq '}'){$depth--};$end++}
  if($depth){throw "Unclosed production function $signature"}
  $out+=$source.Substring($start,$end-$start)+[Environment]::NewLine
 }
 [IO.File]::WriteAllText((Join-Path $work 'crosshair_source_impl.inc'),$out,[Text.UTF8Encoding]::new($false))
 $vcvars=$env:VCVARS
 if(-not $vcvars){$vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe';$vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath;$vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'}
 $flags=switch($Configuration){'Debug'{@('/Od /MTd /D _DEBUG')}'Release'{@('/O2 /Oy- /MT /D NDEBUG')}default{@('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')}}
 foreach($mode in $flags){
  $exe=Join-Path $work 'crosshair-source.exe';$runner=Join-Path $work 'build.cmd'
  [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $mode /I`"$repo/src/shared`" /I`"$work`" /Fe:`"$exe`" /Fo:`"$work/source.obj`" `"$PSScriptRoot/tests/CrosshairSourceTests.cpp`"`r`n",[Text.Encoding]::ASCII)
  & $env:ComSpec /d /c $runner
  if($LASTEXITCODE){throw 'Crosshair source fixture did not compile'}
  & $exe
  if($LASTEXITCODE){throw 'Crosshair source fixture failed'}
 }
} finally {
 if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-crosshair-source-*'){throw 'Unexpected fixture cleanup path'}
 Remove-Item -LiteralPath $work -Recurse -Force
}
