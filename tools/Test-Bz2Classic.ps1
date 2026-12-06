<# T-663: BZ2 Effects. The pure part (tools/tests/Bz2ClassicTests.cpp over
   src/shared/Bz2Classic.h) in debug and the release flags, the call at a
   mission start, the switch and its card, and that nothing of BZ2's is in
   VRV's files. #>
[CmdletBinding()]
param()
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$shared=Join-Path $repo 'src/shared'
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-bz2-classic-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
function Assert([bool]$Ok,[string]$What) {if(-not $Ok) {throw "FAIL: $What"}; Write-Host "PASS: $What"}
try {
    # The call: after the death effects, before the weapon effects (which then leave BZ2's files alone).
    $boot=[IO.File]::ReadAllText((Join-Path $shared 'WorkshopBootstrap.cpp'))
    Assert ($boot -match '#include "Bz2ClassicHost\.h"') 'WorkshopBootstrap includes Bz2ClassicHost.h'
    $call=$boot.IndexOf('vrv::bz2classic::Project(sourceOdfs,projected')
    Assert ($call -gt 0) 'a mission start projects BZ2 Effects over the game''s ODFs'
    Assert ($call -gt $boot.IndexOf('ProjectDeathFx(') -and $call -lt $boot.IndexOf('vrv::runtime::weaponfx::ProjectWeaponFx(')) 'BZ2 Effects come before the weapon effects'
    Assert ($boot -match 'ResolveActiveSource\(' -and $boot -notmatch 'C:\\\\Program Files \(x86\)\\\\Battlezone II') 'WorkshopBootstrap uses unified BZ2 resolver with no duplicated install discovery'
    $around=$boot.Substring([Math]::Max(0,$call-600),900)
    Assert ($around -match 'catch\(const std::exception& error\)') 'a BZ2 that cannot be read leaves the rest of the projection'
    # T-673: the weapon effects find BZ2's files by this mark and put the sparks over them.
    $fxText=[IO.File]::ReadAllText((Join-Path $shared 'WeaponFx.h'));$classicText=[IO.File]::ReadAllText((Join-Path $shared 'Bz2Classic.h'))
    Assert ($fxText -match 'kBZ2_MARK = "// VRV BZ2 effects"' -and $classicText -match 'kMARK = "// VRV BZ2 effects \(T-663') 'the weapon effects know the mark of a file BZ2 Effects drew'
    $build=[IO.File]::ReadAllText((Join-Path $repo 'build.cmd'))
    Assert (([regex]::Matches($build,'shared\\Bz2ClassicHost\.cpp')).Count -eq 2) 'Strategy02 and Instant build the host'
    $extras=[IO.File]::ReadAllText((Join-Path $shared 'Extras.h'))
    Assert ($extras -match '\{ "classicfx", "BZ2 Effects: [^"]+", \{ "Off", "On" \} \}') 'the BZ2 Effects switch'
    $hostText=[IO.File]::ReadAllText((Join-Path $shared 'Bz2ClassicHost.cpp'))
    Assert ($hostText -match 'vrv::extras::Chosen\("classicfx"\)') 'the host reads the switch from the profile'
    Assert ($hostText -match 'VRV-bz2\.txt' -and $hostText -match 'patch13\.pak' -and $hostText -notmatch 'UEPPreRelease\.pak"') 'BZ2 from VRV-bz2.txt, its paks with 1.3''s patch, not the expansion pack'
    Assert ($hostText -match 'if\(IsNetworkOn\(\) && CountPlayers\(\) > 1\)\s*\{\s*VrvLog\("BZ2 Effects: the game''s own in a network game' -and $hostText.IndexOf('CountPlayers() > 1') -lt $hostText.IndexOf('Source source;',$hostText.IndexOf('int Project('))) 'with other players the game''s own, before BZ2 is read'
    $vars=[IO.File]::ReadAllText((Join-Path $repo 'mod/Data/Config/Escape/vrv_heal_vars.cfg'))
    Assert ($vars -match 'CreateInteger\("vrv\.extras\.classicfx", 0\)') 'the page''s variable exists before the DLL reads it'
    $page=[IO.File]::ReadAllText((Join-Path $repo 'mod/Data/Config/Escape/vrv_escape_extras.cfg'))
    Assert ($page -match 'vrv_preview_bz2_effects\.dds' -and $page -match 'Text\("BZ2 Effects"\)') 'the card on VRV Extras'
    Assert (Test-Path -LiteralPath (Join-Path $repo 'mod/Data/Previews/vrv_preview_bz2_effects.dds')) 'the card''s picture (VRV''s own drawing)'

    # Nothing of BZ2's in VRV's files: no texture under VRV's names for BZ2's, none under BZ2's effect texture names.
    $bz2Names='^(vrvbz2_.*|(blast|bulhit|dirt|fire|flame2?|flare|grndchar|ground|gunk|lightflare|lighthalo|particle|plasma|raindrop|ring|sflash|smoke|spark|static|trail2?|twin|vsmoke|wasplat|wave)\.(tga|dds|pic))$'
    $carried=@(Get-ChildItem -LiteralPath (Join-Path $repo 'mod') -Recurse -File | Where-Object { $_.Name -match $bz2Names })
    Assert ($carried.Count -eq 0) 'VRV carries no BZ2 texture (they are made from the player''s own BZ2)'

    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $fixture=Join-Path $PSScriptRoot 'tests/Bz2ClassicTests.cpp'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        $exe=Join-Path $work 'bz2.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/bz2.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw "Bz2Classic fixture did not compile ($flags)."}
        & $exe
        if($LASTEXITCODE) {throw "Bz2Classic fixture failed ($flags)."}
        Write-Host "PASS: Bz2ClassicTests ($flags)"
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-bz2-classic-*') {throw 'Unsafe Bz2Classic fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
