<# Execute the PLAY NOW draw (src/shared/PlayRoll.h) without the game, in the
debug and the release build. -Control also runs the fixture against broken
copies of the header (each must fail). #>
[CmdletBinding()]
param([switch]$Control, [string]$RollHeader)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-play-roll-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $fixture=Join-Path $PSScriptRoot 'tests/PlayRollTests.cpp'
    # Compile the actual mission handoff with the draw, including on a
    # preimage: source-only assertions missed native CONST assignments.
    $hostSource=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/PlayNowMenu.h'))
    $start=[regex]::Match($hostSource,'(?ms)^inline void NoteStartedGame\(\)\r?\n\{.*?^\}').Value
    if(-not $start) {throw 'PLAY NOW start handoff was not found.'}
    [IO.File]::WriteAllText((Join-Path $work 'PlayNowStart.inc'),$start,[Text.Encoding]::ASCII)
    function Invoke-Fixture([string]$Include,[string]$Flags) {
        $exe=Join-Path $work 'playroll.exe';$runner=Join-Path $work 'build.cmd'
        $upgrade=if([IO.File]::ReadAllText((Join-Path $Include 'PlayRoll.h')).Contains('inline std::string UpgradeRoll(')) {1} else {0}
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $Flags /D VRV_ROLL_UPGRADE=$upgrade /I`"$work`" /I`"$Include`" /Fe:`"$exe`" /Fo:`"$work/playroll.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner | Out-Host
        if($LASTEXITCODE) {throw 'PLAY NOW fixture did not compile.'}
        & $exe 2>&1 | Out-Host
        return $LASTEXITCODE
    }
    $shared=Join-Path $repo 'src/shared'
    if($RollHeader) {
        $override=Join-Path $work 'preimage';New-Item -ItemType Directory $override | Out-Null
        Copy-Item -LiteralPath (Join-Path $shared 'AutoStart.h'),(Join-Path $shared 'GuideLinks.h') -Destination $override
        Copy-Item -LiteralPath $RollHeader -Destination (Join-Path $override 'PlayRoll.h')
        $shared=$override
    }
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        if(Invoke-Fixture $shared $flags) {throw 'PLAY NOW fixture failed.'}
    }
    if($Control) {
        $source=[IO.File]::ReadAllText((Join-Path $shared 'PlayRoll.h'))
        $broken=[ordered]@{
            'Random race includes Cerberi'='if(my < 0) my = rng.Below(3);=>if(my < 0) my = rng.Below(4);'
            'seed ignored'='Rng rng(seed);=>Rng rng(7);'
            'FFA filter dropped'='if(mapChoice == 2) return m.bases >= 2;=>if(mapChoice == 2) return true;'
            'Random FFA falls back to the pool'='if(out.empty()) for(const auto &m : maps) if(Fits(m, mapChoice)) out.push_back(m);=>if(out.empty()) return PoolMaps(maps, pool);'
            'skipped maps unmarked'='(fits ? "" : "  (not " + kind + ": skipped)")=>std::string()'
            'unsafe preview shown'='if(!((c >= ''a'' && c <= ''z'') || (c >= ''A'' && c <= ''Z'') || (c >= ''0'' && c <= ''9'') || c == ''_'' || c == ''-'' || c == ''.'')) picture = false;=>if(c == 0) picture = false;'
            'options before the map loads'='Add(c, "cmd(\"shell.instant.loadDataSelChanged\");");=>'
            'map filename parsed as tokens'='Add(c, "Cmd(\"shell.instant.name ''%s''\");", file.c_str());=>Add(c, "Cmd(\"shell.instant.name %s\");", file.c_str());'
            'player race handoff dropped'='Add(c, "Cmd(\"vrv.play.startmyrace %d\");", kRace[my]);=>'
            'computer race handoff dropped'='Add(c, "Cmd(\"vrv.play.starthisrace %d\");", kRace[cpu]);=>'
            'stock plans for every race'="if(aip == 6 && (kRace[cpu] == 'e' || kRace[cpu] == 'c')) aip = 0;=>"
            'old presets keep their slots'='const int moved = slot == 1 ? 1 : (slot >= 3 && slot <= 9) ? slot + 1 : 0;=>const int moved = slot;'
            'PLAY NOW slot not moved'='std::to_string(d <= 2 ? (d < 1 ? 1 : d) : (d >= 10 ? 10 : d + 1))=>std::to_string(d)'
            'map pool ignored'='return out.empty() ? maps : out;=>return maps;'
            'pool takes any name'='if(!entry) return false;=>if(!entry) { pool.push_back(file); return true; }'
            'Enhance AI weapons dropped'='Add(c, "Cmd(\"vrv.match.enhanceaiweapons %d\");", p.value[EnhanceAiWeapons] == 1 ? 1 : 0);=>'
            'Enhance AI weapons rolls on'='p.value[EnhanceAiWeapons] == 1 ? 1 : 0);=>1);'
            'moved file moved again'='if(values.empty() || values.find(kLAYOUT_LINE) != std::string::npos) return values;=>if(values.empty()) return values;'
        }
        $bad=Join-Path $work 'broken';New-Item -ItemType Directory -Path $bad | Out-Null
        Copy-Item -LiteralPath (Join-Path $shared 'AutoStart.h'),(Join-Path $shared 'GuideLinks.h') -Destination $bad
        $red=0
        foreach($k in $broken.Keys) {
            $pair=$broken[$k] -split '=>',2
            if(-not $source.Contains($pair[0])) {throw "Control '$k' no longer matches PlayRoll.h."}
            [IO.File]::WriteAllText((Join-Path $bad 'PlayRoll.h'),$source.Replace($pair[0],$pair[1]))
            if(Invoke-Fixture $bad '/Od /MTd /D _DEBUG') {$red++} else {Write-Host "CONTROL FAIL: '$k' passed"}
        }
        if($red -ne $broken.Count) {throw 'A broken PLAY NOW draw was not detected.'}
        Write-Host "PASS: $red of $($broken.Count) broken draws detected."
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-play-roll-*') {throw 'Unexpected fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
