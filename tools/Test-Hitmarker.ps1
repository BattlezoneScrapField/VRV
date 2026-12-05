<# The hitmarker without the game (Hitmarker.h): the class of a measured
loss of a victim's hull, priority between marks, their timelines, and the
X's pixels and DDS at the HUD scales of the Options. #>
[CmdletBinding()]
param([string]$SourceRoot, [string]$HostSource)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-hitmarker-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $shared=Join-Path $repo 'src/shared'
    if(-not $HostSource) { $HostSource=Join-Path $shared 'HitmarkerHost.cpp' }
    $text=[IO.File]::ReadAllText($HostSource)
    $implementation=''
    $utils=[IO.File]::ReadAllText((Join-Path $shared 'MapUtils.h'))
    $start=$utils.IndexOf('inline bool GetODFStringInherited(')
    $end=$utils.IndexOf('// Forward speed', $start)
    if($start -lt 0 -or $end -lt 0) {throw 'ODF inheritance helper not found.'}
    $implementation+=$utils.Substring($start,$end-$start)+"`r`n"
    if(-not $text.Contains('void ObserveOrdnance(')) {$implementation+='void ObserveOrdnance(int,int,const char*) {}'+"`r`n"}

    foreach($signature in @('bool SoundPlayback(', 'void WarmSounds()', 'bool PrepareStyle(', 'void Rebuild(', 'void WarmStyles()', 'void CatalogWeapons(', 'State::Weapon WeaponForOrdnance(', 'State::Weapon DamageWeapon(', 'State::Weapon WeaponAtDamage(', 'void StopSounds()', 'void Play(Kind Which)', 'void Show()', 'void FollowReticle()', 'void Resolve()', 'void ObserveDamage(', 'void ObserveOrdnance(', 'void ObserveShieldDamage(', 'void ObserveKill(', 'void ForgetObject(', 'void Begin()')) {
        $start=if($signature -eq 'void Rebuild('){$text.LastIndexOf($signature)}else{$text.IndexOf($signature)}
        if($start -lt 0) {
            if($signature -eq 'void StopSounds()'){$implementation+='void StopSounds() {}'+"`r`n";continue}
            if($signature -eq 'bool SoundPlayback('){continue}
            if($signature -eq 'void ObserveShieldDamage('){$implementation+='void ObserveShieldDamage(int,int,float,int) {}'+"`r`n";continue}
            if($signature -in @('State::Weapon WeaponForOrdnance(', 'State::Weapon WeaponAtDamage(', 'void ObserveOrdnance(')) {continue}
            throw "Hitmarker host method not found: $signature"
        }
        $open=$text.IndexOf('{',$start); $depth=1; $end=$open+1
        while($end -lt $text.Length -and $depth -gt 0) {if($text[$end] -eq '{') {$depth++}; if($text[$end] -eq '}') {$depth--}; $end++}
        if($depth -ne 0) {throw 'Unclosed hitmarker host method.'}
        $body=$text.Substring($start,$end-$start)
        if($signature -eq 'void Play(Kind Which)'){$body=$body.Replace('void Play(Kind Which)','void ProductionPlay(Kind Which)')}
        $implementation+=$body+"`r`n"
    }
    $rebuildDeclaration=if($text.Contains('void Rebuild(const std::vector<Style>& warm)')){'void Rebuild(const std::vector<Style>& warm = {});'}else{'void Rebuild();'}
    [IO.File]::WriteAllText((Join-Path $work 'hitmarker_host_impl.inc'),$rebuildDeclaration+"`r`n"+$implementation,[Text.UTF8Encoding]::new($false))
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    foreach ($fixtureName in @('HitmarkerTests.cpp','HitmarkerSoundTests.cpp','HitmarkerHostTests.cpp','HitmarkerEditorTests.cpp')) {
    $fixture=Join-Path $PSScriptRoot "tests/$fixtureName"
    $exe=Join-Path $work 'hitmarker.exe';$runner=Join-Path $work 'build.cmd'
    foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /I`"$work`" /Fe:`"$exe`" /Fo:`"$work\hitmarker.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'Hitmarker fixture did not compile.'}
    & $exe
    if($LASTEXITCODE) {throw 'Hitmarker checks failed.'}
    }
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-hitmarker-*') {throw 'Unexpected hitmarker fixture path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
