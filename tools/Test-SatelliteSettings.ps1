[CmdletBinding()]
param([string]$HostSource,[string]$HeaderSource,[switch]$InputHost,[switch]$NativeCameraHost,
    [ValidateSet('Both','Debug','Release')][string]$Mode='Both')
$ErrorActionPreference='Stop'
if($NativeCameraHost){$InputHost=$true}
$repo=Split-Path $PSScriptRoot -Parent
if(-not $HostSource){$HostSource=Join-Path $repo 'src/shared/SatelliteRtsHost.cpp'}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-satellite-settings-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $source=[IO.File]::ReadAllText($HostSource)
    $lexical=[regex]::Replace($source, '(?s)/\*.*?\*/|//[^\r\n]*|"(?:\\.|[^"\\])*"|''(?:\\.|[^''\\])*''',
        [Text.RegularExpressions.MatchEvaluator]{param($m) ' ' * $m.Length})
    $body=([regex]::Matches($source,'(?m)^constexpr DWORD kRva\w+\s*=\s*0x[0-9a-f]+;[^\r\n]*') | ForEach-Object Value) -join [Environment]::NewLine
    $signatures=@('float QueryPref(', 'Settings ReadLiveSettings(', 'ContextSnapshot CaptureContext(')
    # T-937: the stock Satellite Nav Name box is a focused native ICEdit.
    # Older subjects have no such probe and their CaptureContext never calls it.
    if($source.Contains('bool FocusedEdit(')){$signatures=@('bool FocusedEdit(')+$signatures}
    if($InputHost){$signatures=@('struct OverlayUnitPath {','struct RuntimeHostState {','RuntimeHostState &Host(','bool IsSatelliteActive(')+$signatures+@(
        'std::uint32_t SamplePhysicalKeys(', 'void PushOrderRequest(', 'std::vector<Handle> AllObjects(',
        'int ReadSelectedUnits(', 'bool CursorOver3DWorld(', 'struct CursorHitCache {', 'CursorHitCache &LastCursorHit(',
        'void NoteCursorHit(', 'bool CachedCursorHit(', 'bool ReadCursorGroundOrTarget(',
        'void __cdecl OnBeforePlayerWasd(', 'void HandleSatelliteHotkeys(',
        'void __fastcall HookedSatelliteUpdate(', 'void __cdecl HookedCommandProcess(',
        'void AppendTerrainQuad(', 'void WaypointColor(', 'void __cdecl RenderWaypointOverlays(',
        'bool EngineAiRoute(', 'bool PathRefreshDue(', 'void PublishOverlayState(', 'bool PopOrderRequest(', 'bool CommandPanelOpen(')}
    # Older subjects lack the independent camera/UI gate. Keeping this optional
    # lets the identical input oracle execute their actual broken adapter.
    if($InputHost -and $source.Contains('bool CameraCursorOverUi(')){
        $signatures=@('bool CameraCursorOverUi(')+$signatures
    }
    # T-616 replaced the CurUser +0x70 gate with the UI gate and a cached
    # terrain pick; older subjects keep their own helpers.
    $signatures=@($signatures | Where-Object { -not ($_ -in @('bool CursorOver3DWorld(','struct CursorHitCache {','CursorHitCache &LastCursorHit(','void NoteCursorHit(','bool CachedCursorHit(')) -or $source.Contains($_) })
    # T-643 helpers precede the command hook; older subjects lack them.
    if($InputHost){
        if($source.Contains('formation::Order DefaultGroundOrder(')){
            $at=[array]::IndexOf($signatures,'void HandleSatelliteHotkeys(')
            if($at -ge 0){$signatures=@($signatures[0..($at-1)])+@('formation::Order DefaultGroundOrder(')+@($signatures[$at..($signatures.Count-1)])}
        }
        $helpers=@('void ConsumeLeftClick(','void RestoreKeptSelection(','void KeepProductionSelection(',
            'bool RaycastReticleGround(','GroundOrderWatch::Unit GroundOrderOf(','bool IsRecentVrvGoto(','void ObserveGroundOrder(') | Where-Object { $source.Contains($_) }
        $at=[array]::IndexOf($signatures,'void __cdecl HookedCommandProcess(')
        if($helpers -and $at -ge 0){$signatures=@($signatures[0..($at-1)])+@($helpers)+@($signatures[$at..($signatures.Count-1)])}
    }
    $groundOrder=$InputHost -and $source.Contains('struct GroundOrderWatch {')
    if($groundOrder){$signatures=@('struct GroundOrderWatch {')+$signatures}
    $formationInput=$InputHost -and $source.Contains('struct OrderCue {')
    if($formationInput){
        $signatures=@('struct OrderCue {','struct NativeAiRoutes {','const NativeAiRoutes& NativeRoutes(')+$signatures
        $at=[array]::IndexOf($signatures,'RuntimeHostState &Host(')
        if($at -ge 0){$signatures=@($signatures[0..$at])+@('struct VisualRoutes {','VisualRoutes &VisualRouteWork(')+@($signatures[($at+1)..($signatures.Count-1)])}
        $at=[array]::IndexOf($signatures,'void __cdecl RenderWaypointOverlays(')
        $signatures=@($signatures[0..($at-1)])+@('bool GroundLegPassable(')+@($signatures[$at..($signatures.Count-1)])
        # The Paths page's look and marker helpers are used by both the
        # renderer and the producer; extract them before the renderer.
        $at=[array]::IndexOf($signatures,'void __cdecl RenderWaypointOverlays(')
        $signatures=@($signatures[0..($at-1)])+@('struct PathLook {','PathLook ReadPathLook(')+@($signatures[$at..($signatures.Count-1)])
        if($source.Contains('vrv::radarroutes::Settings ReadRadarSettings(')){
            $at=[array]::IndexOf($signatures,'void __cdecl RenderWaypointOverlays(')
            $signatures=@($signatures[0..($at-1)])+@('vrv::radarroutes::Settings ReadRadarSettings(')+@($signatures[$at..($signatures.Count-1)])
        }
        if($source.Contains('struct RouteDemand {')){
            $at=[array]::IndexOf($signatures,'void __cdecl RenderWaypointOverlays(')
            $signatures=@($signatures[0..($at-1)])+@('struct RouteDemand {')+@($signatures[$at..($signatures.Count-1)])
        }
        $at=[array]::IndexOf($signatures,'void __cdecl RenderWaypointOverlays(')
        $signatures=@($signatures[0..($at-1)])+@('void ApplyColourPalette(','void PathColour(','void AppendTerrainMark(')+@($signatures[$at..($signatures.Count-1)])
        if($source.Contains('float PathTerrainHeight(')){
            $at=[array]::IndexOf($signatures,'void AppendTerrainQuad(')
            $extra=@('__declspec(noinline) float PathTerrainCell(')
            if($source.Contains('TerrainCellCache &OverlayTerrainCells(')){$extra+=@('TerrainCellCache &OverlayTerrainCells(','RibbonGeometryCache &OverlayRibbonCache(','OverlayRenderStats &OverlayStats(')}
            $extra+=@('float PathTerrainHeight(')
            $signatures=@($signatures[0..($at-1)])+$extra+@($signatures[$at..($signatures.Count-1)])
        }
        if($source.Contains('bool UnitSelectedNow(')){
            $at=[array]::IndexOf($signatures,'void __cdecl RenderWaypointOverlays(')
            $signatures=@($signatures[0..($at-1)])+@('bool UnitSelectedNow(')+@($signatures[$at..($signatures.Count-1)])
        }
        if($source.Contains('void InvalidateRouteCache(')){$signatures+=@('void InvalidateRouteCache(')}
        if($source.Contains('void InvalidateRouteRegion(')){$signatures+=@('void InvalidateRouteRegion(')}
        $signatures+=@('void PublishPoolOrders(')
    }
    if($InputHost -and $source.Contains('struct NativeCameraScope {')){
        $signatures+=@('void ApplyViewPreferences(', 'float CameraFrameDt(', 'struct NativeCameraScope {')
        # T-676: older subjects keep the game's far plane.
        if($source.Contains('void KeepObjectsInView(')){$signatures+=@('void KeepObjectsInView(')}
        # Helpers must precede the update body in the extracted translation unit.
        $signatures=@($signatures | Where-Object {$_ -ne 'void __fastcall HookedSatelliteUpdate('})+@('void __fastcall HookedSatelliteUpdate(')
    }
    foreach($signature in $signatures){
        $start=$source.IndexOf($signature);if($start -lt 0){throw "Missing production function: $signature"}
        $open=$lexical.IndexOf('{',$start);$depth=1;$end=$open+1
        while($end -lt $source.Length -and $depth -gt 0){if($lexical[$end] -eq '{'){$depth++};if($lexical[$end] -eq '}'){$depth--};$end++}
        if($depth){throw "Unclosed production function: $signature"}
        if($signature.StartsWith('struct ')){$end++}
        $body+=[Environment]::NewLine+$source.Substring($start,$end-$start)
    }
    $body='namespace vrv { namespace satrts {'+[Environment]::NewLine+$body+[Environment]::NewLine+'}}'
    [IO.File]::WriteAllText((Join-Path $work 'satellite_settings_host_impl.inc'),$body,[Text.UTF8Encoding]::new($false))
    $fixture=if($NativeCameraHost){'SatelliteCameraHostTests.cpp'}elseif($InputHost){'SatelliteInputHostTests.cpp'}else{'SatelliteSettingsHostTests.cpp'}
    $includeDir=Join-Path $repo 'src/shared'
    if($HeaderSource){
        $includeDir=Join-Path $work 'subject'
        New-Item -ItemType Directory -Path $includeDir | Out-Null
        Copy-Item -LiteralPath $HeaderSource -Destination (Join-Path $includeDir 'SatelliteRts.h')
        Copy-Item -LiteralPath (Join-Path $repo 'src/shared/SatelliteRtsHost.h') -Destination $includeDir
        Copy-Item -LiteralPath (Join-Path $repo 'src/shared/OrderFormation.h') -Destination $includeDir
    }
    $vcvars=$env:VCVARS
    if(-not $vcvars){
        $vswhere=Join-Path ([Environment]::GetFolderPath('ProgramFilesX86')) 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $builds=@(@{Name='Debug';Flags='/Od /MTd /D _DEBUG'},@{Name='Release';Flags='/O2 /Oy- /MT /D NDEBUG'})
    foreach($build in $builds){
        if($Mode -ne 'Both' -and $Mode -ne $build.Name){continue}
        $flags=$build.Flags
        if($groundOrder){$flags+=' /D VRV_TEST_GROUND_ORDER'}
        if($formationInput){$flags+=' /D VRV_TEST_FORMATION_INPUT'}
        Write-Output ($build.Name+': '+$fixture)
        $exe=Join-Path $work 'settings.exe';$runner=Join-Path $work 'build.cmd'
        $caseWork=Join-Path $work ([guid]::NewGuid().ToString('N'))
        New-Item -ItemType Directory -Path $caseWork | Out-Null
        $command=@(
            '@echo off'
            ('call "{0}" >nul || exit /b 1' -f $vcvars)
            ('cl /nologo /EHsc /W4 /WX /std:c++17 {0} /I"{6}" /I"{1}/src/shared" /I"{2}" /Fe:"{3}" /Fo:"{2}/settings.obj" "{4}/tests/{5}"' -f $flags,$repo,$work,$exe,$PSScriptRoot,$fixture,$includeDir)
        ) -join [Environment]::NewLine
        [IO.File]::WriteAllText($runner,$command+[Environment]::NewLine,[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'Satellite production settings/context fixture did not compile.'}
        & $exe $caseWork
        if($LASTEXITCODE){throw 'Satellite production settings/context fixture failed.'}
    }
}finally{
    $resolved=[IO.Path]::GetFullPath($work)
    if((Split-Path $resolved -Parent) -ine $tempRoot -or (Split-Path $resolved -Leaf) -notlike 'VRV-satellite-settings-*'){throw 'Unexpected Satellite fixture cleanup path.'}
    Remove-Item -LiteralPath $resolved -Recurse -Force
}
