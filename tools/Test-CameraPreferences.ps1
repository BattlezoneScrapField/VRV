[CmdletBinding()]
param([string]$PrefsHostSource,[string]$CursorSource,[ValidateSet('Both','Debug','Release')][string]$Mode='Both')
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
if(-not $PrefsHostSource){$PrefsHostSource=Join-Path $repo 'src/shared/GamePrefsHost.cpp'}
if(-not $CursorSource){$CursorSource=Join-Path $repo 'src/shared/HudCursor.cpp'}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-camera-prefs-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
function Extract([string]$Path,[string[]]$Required,[string[]]$Optional,[string]$Target){
    $source=[IO.File]::ReadAllText($Path)
    $lexical=[regex]::Replace($source,'(?s)/\*.*?\*/|//[^\r\n]*|"(?:\\.|[^"\\])*"|''(?:\\.|[^''\\])*''',[Text.RegularExpressions.MatchEvaluator]{param($m)' '*$m.Length})
    $out=''
    foreach($signature in $Required+$Optional){
        $start=$source.IndexOf($signature)
        if($start -lt 0){if($Optional -contains $signature){continue};throw "Missing production function $signature"}
        $open=$lexical.IndexOf('{',$start);$depth=1;$end=$open+1
        while($end -lt $source.Length -and $depth){if($lexical[$end] -eq '{'){$depth++};if($lexical[$end] -eq '}'){$depth--};$end++}
        if($depth){throw "Unclosed production function $signature"}
        if($signature.StartsWith('struct ')){$end++}
        $out+=$source.Substring($start,$end-$start)+[Environment]::NewLine
    }
    [IO.File]::WriteAllText((Join-Path $work $Target),$out,[Text.UTF8Encoding]::new($false))
}
try {
    $prefsText=[IO.File]::ReadAllText($PrefsHostSource)
    $radarSwitch=$prefsText.Contains('bool UsesExperimentalRadar(')
    # Audit X: the panel stage timers call this helper, so the sliced fixture
    # carries its exact body just as the production translation unit does.
    $prefsFunctions=@('std::uint64_t NowUs(','struct State','State &Current(','bool WriteAll(','float GameOf(')
    if($radarSwitch){$prefsFunctions+='bool UsesExperimentalRadar('}
    $prefsFunctions+=@('float Kept(','void Put(','int AdoptMenu(')
    Extract $PrefsHostSource $prefsFunctions @() 'camera_prefs_state.inc'
    $store=if([IO.File]::ReadAllText($PrefsHostSource).Contains('bool Store(')){'bool Store('}else{'void Store('}
    Extract $PrefsHostSource @($store) @('void ViewEdited(','void EndSlider(','void Slide(') 'camera_prefs_store.inc'
    Extract $PrefsHostSource @('std::string ReadAll(','std::string RadarSpriteSource(',
        'void ApplyRadarColours(','void AdoptLegacyRadar(') @() 'camera_radar.inc'
    Extract $PrefsHostSource @('bool ApplyGridDensity(') @('void ApplyRaceProfiles(') 'camera_radar_grid.inc'
    Extract $PrefsHostSource @('float Now(','std::string ValueText(','void ShowValues(','void SetStatus(const std::string &text) {',
        'bool Make(','void Press(','void Reset(','void ShowPick(','void ShowHelp(','int Act(','bool ShowScaled(','bool Show(','void Hide(','bool Shown(',
        'int Click(','float LiveValue(') @('void ShowRacePreviewText(','void Drag(') 'camera_prefs_host.inc'
    Extract $CursorSource @('struct Click','struct State','State &Shared(','unsigned ButtonOf(',
        'LRESULT CALLBACK MouseHook(','bool TakeClick(','void Stop(') @('bool HeldPointer(') 'camera_cursor.inc'
    $features=''
    if($radarSwitch){$features+="#define VRV_HAS_SHARED_RADAR_SWITCH 1`n"}
    if($prefsText.Contains('IFace_ExecScaled(')){$features+="#define VRV_HAS_SCALED_PREFS_PANEL 1`n"}
    if([IO.File]::ReadAllText($PrefsHostSource).Contains('void Drag(')){$features+="#define VRV_HAS_PREF_DRAG 1`n"}
    if([IO.File]::ReadAllText($CursorSource).Contains('bool HeldPointer(')){$features+="#define VRV_HAS_HELD_POINTER 1`n"}
    [IO.File]::WriteAllText((Join-Path $work 'camera_features.inc'),$features,[Text.Encoding]::ASCII)
    $vcvars=$env:VCVARS
    if(-not $vcvars){
        $vswhere=Join-Path ([Environment]::GetFolderPath('ProgramFilesX86')) 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    foreach($build in @(@{Name='Debug';Flags='/Od /MTd /D _DEBUG'},@{Name='Release';Flags='/O2 /Oy- /MT /D NDEBUG'})){
        if($Mode -ne 'Both' -and $Mode -ne $build.Name){continue}
        $exe=Join-Path $work 'camera.exe';$runner=Join-Path $work 'build.cmd'
        $command=@('@echo off',('call "{0}" >nul || exit /b 1' -f $vcvars),
            ('cl /nologo /EHsc /W4 /WX /std:c++17 {0} /I"{1}/src/shared" /I"{2}" /Fe:"{3}" /Fo:"{2}/camera.obj" "{4}/tests/CameraPreferencesTests.cpp"' -f $build.Flags,$repo,$work,$exe,$PSScriptRoot)) -join [Environment]::NewLine
        [IO.File]::WriteAllText($runner,$command+[Environment]::NewLine,[Text.Encoding]::ASCII)
        Write-Output ($build.Name+': camera preferences/held-pointer production adapters')
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'Camera preferences fixture did not compile.'}
        $caseWork=Join-Path $work $build.Name
        New-Item -ItemType Directory -Path $caseWork | Out-Null
        & $exe $caseWork
        if($LASTEXITCODE){throw 'Camera preferences fixture failed.'}
    }
}finally{
    $resolved=[IO.Path]::GetFullPath($work)
    if((Split-Path $resolved -Parent) -ine $tempRoot -or (Split-Path $resolved -Leaf) -notlike 'VRV-camera-prefs-*'){throw 'Unexpected camera preferences cleanup path.'}
    Remove-Item -LiteralPath $resolved -Recurse -Force
}
