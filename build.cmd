@echo off
rem Build the VRV mission DLLs for Battlezone Combat Commander (x86, MSVC v143).
rem
rem Usage: build.cmd [release^|debug^|test] [dll ...]
rem        build.cmd native [dll ...] - isolated native Workshop preview build
rem   With no dll names all five gameplay DLLs and VrvPrepare are built.
rem
rem The DLLs carry the stock file names on purpose: maps pick their DLL by name
rem (dllName in the .bzn), and VRV ships as a config mod, so every player in a
rem game loads the same files and the names never collide with the stock ones.
rem
rem Environment overrides:
rem   BZCC_DIR  - required: BZCC folder holding ScriptUtils.h and battlezone2.lib
rem   VCVARS    - path to vcvars32.bat
rem   VRV_DIRECT_SOURCE_MAPS=1 - experimental Workshop catalogue build only.
rem                              Not enabled in ordinary releases.

setlocal EnableExtensions EnableDelayedExpansion
set "HERE=%~dp0"
rem The tests below run in Windows PowerShell 5.1. Started from pwsh 7 it inherits
rem the module path of 7 and loses Get-FileHash; unset, it finds its own.
set "PSModulePath="
set "CONFIG=%~1"
if "%CONFIG%"=="" set "CONFIG=release"
if /i "%CONFIG%"=="native" set "VRV_DIRECT_SOURCE_MAPS=1"
rem build.cmd test: a release build with the in-game test scenarios (src\shared\VrvTestHooks.h).
if /i "%CONFIG%"=="test" (set "VRV_TEST_HOOKS=1") else set "VRV_TEST_HOOKS="
shift
set "TARGETS="
:collect
if not "%~1"=="" (
  set "TARGETS=!TARGETS! %~1"
  shift
  goto collect
)
if "%TARGETS%"=="" set "TARGETS=Strategy02 Instant deathmatch01 mpinstant StratCTF VrvPrepare"

if "%BZCC_DIR%"=="" (
  echo ERROR: Set BZCC_DIR to the BZCC install folder holding ScriptUtils.h and battlezone2.lib.
  exit /b 1
)
if "%VCVARS%"=="" (
  for /f "usebackq delims=" %%I in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VCVARS=%%I\VC\Auxiliary\Build\vcvars32.bat"
)
if not exist "%VCVARS%" (
  echo ERROR: vcvars32.bat not found. Install VS 2022 Build Tools with the C++ workload or set VCVARS.
  exit /b 1
)
if not exist "%BZCC_DIR%\ScriptUtils.h" (
  echo ERROR: "%BZCC_DIR%\ScriptUtils.h" not found. Set BZCC_DIR to the BZCC install folder.
  exit /b 1
)

rem vcvars32 looks for vswhere on PATH; give it the installer folder so it stays quiet.
set "PATH=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer;%PATH%"
call "%VCVARS%" >nul || exit /b 1

rem Guard actual x86 callback ABI in debug AND release before producing DLLs.
rem T-327: /Od alone missed bool AL versus EAX and shipped dead native keys.
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineCommandInput.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-CommandMarker.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-NativeOrderStream.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineMessages.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineDetour.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineBuildQueueFault.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineWorldMotionFault.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineEditorBrushFault.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineRadarGridFault.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineGroupCapacityFault.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineCommandMarkerFault.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineApiVtableFault.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineLifecycleFault.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineLodGateDebt.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineMeshBuildGuardCapacity.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineMeshBuildGuardDegraded.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineMeshBuildGuardLookup.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineEvents.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EnginePilotSteer.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-PilotFpsResponse.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-FrameGuard.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-RenderStores.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-FrameWindow.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-ObjectTrace.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-ChecksumTrace.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineBuildQueue.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineParallelScrap.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineBuildFacing.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-ThirdPersonView.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineBuildProgress.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-BuildProgressUi.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineDyndataGuard.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineMeshBuildGuard.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-SatelliteRts.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-ComBunker.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-PilotFalling.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-PilotRetreat.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-CombatVisuals.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-CombatDraw.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-CombatMarksBench.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-LaserRocket.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EngineCrosshairSharp.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-RadarGrid.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-Hitmarker.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-DamageDirection.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-Announcer.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-Killfeed.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-MeshIcon.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-MeshSurface.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-FontTool.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-WeaponChoice.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-Bz2Classic.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-EditorPath.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-VideoEditing.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-VideoFrameExport.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-MortarBallistics.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-MapPackNames.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-PortableMapCore.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-BuildProvenance.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-RuntimeProjectionCache.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-CompareLiveSessions.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-MeasureProvenance.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-SummarizePerf.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-ReticleSource.ps1" || exit /b 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Test-WorldObjectIndex.ps1" || exit /b 1

set "OUT=%HERE%build\%CONFIG%"

rem P0-01: generate unique compile-time build identity header before compiling.
set "VRV_BUILD_ID="
set "VRV_BUILD_TS="
set "VRV_GIT_REV="
for /f "usebackq tokens=1,* delims==" %%A in (`powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\New-BuildIdentity.ps1" -Mode Header -Config "%CONFIG%"`) do (
  if "%%A"=="BUILD_ID" set "VRV_BUILD_ID=%%B"
  if "%%A"=="TIMESTAMP" set "VRV_BUILD_TS=%%B"
  if "%%A"=="GIT_REV" set "VRV_GIT_REV=%%B"
)
if not defined VRV_BUILD_ID (
  echo ERROR: Failed to generate build identity header.
  exit /b 1
)

set "CFLAGS=/nologo /c /EHsc /W3 /Zi /GS /Gy /std:c++17 /permissive /Zc:wchar_t /Zc:forScope /Zc:inline /utf-8"
set "CFLAGS=%CFLAGS% /D WIN32 /D _WINDOWS /D _CRT_SECURE_NO_WARNINGS /D _CRT_NONSTDC_NO_DEPRECATE"
rem The mission DLL logs this version and shows it in Esc > VRV Orders.
set "VRV_VERSION=dev"
if exist "%HERE%VERSION" set /p VRV_VERSION=<"%HERE%VERSION"
set "CFLAGS=%CFLAGS% /D VRV_VERSION_STR=\"%VRV_VERSION%\""
set "CFLAGS=%CFLAGS% /I "%BZCC_DIR%" /I "%HERE%src""
rem Public 2.0.185 is the supported engine. The compatibility layer supplies
rem extended VRV APIs without importing symbols absent from that executable.
set "CFLAGS=%CFLAGS% /D VRV_PUBLIC_185 /FI "%HERE%src\shared\EngineApi.h""
rem Lockstep multiplayer needs bit-identical float results on every machine.
set "CFLAGS=%CFLAGS% /fp:precise"
if "%VRV_DIRECT_SOURCE_MAPS%"=="1" set "CFLAGS=%CFLAGS% /D VRV_DIRECT_SOURCE_MAPS"
if "%VRV_TEST_HOOKS%"=="1" set "CFLAGS=%CFLAGS% /D VRV_TEST_HOOKS"
rem Static CRT: players may have an older VC++ redistributable than this toolset needs.
if /i "%CONFIG%"=="debug" (
  set "CFLAGS=%CFLAGS% /Od /MTd /D _DEBUG"
  set "LFLAGS_CFG=/DEBUG"
) else (
  set "CFLAGS=%CFLAGS% /O2 /Oy- /MT /D NDEBUG"
  set "LFLAGS_CFG=/DEBUG /OPT:REF /OPT:ICF"
)

set "SRC_Strategy02=strategy\VRVStrat.cpp shared\CpuDirector.cpp shared\CpuTactics.cpp shared\AiDispatch.cpp shared\Portals.cpp shared\Attachments.cpp shared\WorldRules.cpp shared\Carriers.cpp shared\UnitOrders.cpp shared\HuntTactics.cpp shared\HealAll.cpp shared\UnitRadio.cpp shared\UnitDefense.cpp shared\HoverAces.cpp shared\PlayerRestore.cpp shared\MathUtils.cpp shared\DllBase.cpp shared\SplashScreen.cpp shared\ClassicWrecks.cpp shared\VrvLog.cpp shared\DLLUtils.cpp shared\StartKit.cpp shared\TRNAllies.cpp"
set "SRC_Strategy02=%SRC_Strategy02% shared\WorkshopBootstrap.cpp shared\EditorWheel.cpp shared\EditorTerrainHost.cpp shared\EditorBrushHost.cpp shared\EditorPreviewHost.cpp shared\EditorSaveHost.cpp shared\PortableMapHost.cpp shared\SoundPointsHost.cpp shared\EditorTerrainTest.cpp shared\EditorPathHost.cpp shared\HudTunerHost.cpp shared\GamePrefsHost.cpp shared\HitmarkerHost.cpp shared\AnnouncerHost.cpp shared\KillfeedHost.cpp shared\HudBoxesHost.cpp shared\CrosshairHost.cpp shared\ExtrasHost.cpp shared\HudCursor.cpp shared\HudTunerTest.cpp shared\SatelliteRtsHost.cpp shared\SatelliteFogHost.cpp shared\SatelliteMinimapHost.cpp"
if "%VRV_DIRECT_SOURCE_MAPS%"=="1" set "SRC_Strategy02=%SRC_Strategy02% instant\InstantMission.cpp shared\Taunts.cpp"
set "SRC_Instant=instant\InstantMain.cpp instant\InstantMission.cpp shared\CpuDirector.cpp shared\CpuTactics.cpp shared\AiDispatch.cpp shared\Portals.cpp shared\Attachments.cpp shared\WorldRules.cpp shared\Carriers.cpp shared\UnitOrders.cpp shared\HuntTactics.cpp shared\HealAll.cpp shared\UnitRadio.cpp shared\UnitDefense.cpp shared\HoverAces.cpp shared\MathUtils.cpp shared\DllBase.cpp shared\SplashScreen.cpp shared\ClassicWrecks.cpp shared\VrvLog.cpp shared\Taunts.cpp shared\TRNAllies.cpp"
set "SRC_Instant=%SRC_Instant% shared\WorkshopBootstrap.cpp shared\EditorWheel.cpp shared\EditorTerrainHost.cpp shared\EditorBrushHost.cpp shared\EditorPreviewHost.cpp shared\EditorSaveHost.cpp shared\PortableMapHost.cpp shared\SoundPointsHost.cpp shared\EditorTerrainTest.cpp shared\EditorPathHost.cpp shared\HudTunerHost.cpp shared\GamePrefsHost.cpp shared\HitmarkerHost.cpp shared\AnnouncerHost.cpp shared\KillfeedHost.cpp shared\HudBoxesHost.cpp shared\CrosshairHost.cpp shared\ExtrasHost.cpp shared\HudCursor.cpp shared\HudTunerTest.cpp shared\SatelliteRtsHost.cpp shared\SatelliteFogHost.cpp shared\SatelliteMinimapHost.cpp"
set "SRC_Strategy02=%SRC_Strategy02% shared\DamageDirectionHost.cpp shared\AvionicsHost.cpp shared\FontToolHost.cpp shared\WeaponChoiceHost.cpp shared\IdleMinesHost.cpp shared\ExtractorRegenHost.cpp shared\Bz2ClassicHost.cpp shared\MeshLod.cpp shared\MeshOptimizerUnit.cpp"
set "SRC_Instant=%SRC_Instant% shared\DamageDirectionHost.cpp shared\AvionicsHost.cpp shared\FontToolHost.cpp shared\WeaponChoiceHost.cpp shared\IdleMinesHost.cpp shared\ExtractorRegenHost.cpp shared\Bz2ClassicHost.cpp shared\MeshLod.cpp shared\MeshOptimizerUnit.cpp"
set "SRC_deathmatch01=deathmatch\deathmatch01.cpp shared\DllBase.cpp shared\SplashScreen.cpp shared\ClassicWrecks.cpp shared\VrvLog.cpp shared\DLLUtils.cpp shared\PUPMgr.cpp shared\Taunts.cpp shared\Trace.cpp shared\TRNAllies.cpp shared\SatelliteRtsHost.cpp shared\SatelliteFogHost.cpp shared\SatelliteMinimapHost.cpp"
set "SRC_mpinstant=mpinstant\MPInstant.cpp mpinstant\StratInstant.cpp shared\DllBase.cpp shared\SplashScreen.cpp shared\ClassicWrecks.cpp shared\VrvLog.cpp shared\DLLUtils.cpp shared\StartKit.cpp shared\SubMission.cpp shared\Taunts.cpp shared\TRNAllies.cpp shared\SatelliteRtsHost.cpp shared\SatelliteFogHost.cpp shared\SatelliteMinimapHost.cpp"
set "SRC_StratCTF=stratctf\stratctf.cpp shared\DllBase.cpp shared\SplashScreen.cpp shared\ClassicWrecks.cpp shared\VrvLog.cpp shared\DLLUtils.cpp shared\StartKit.cpp shared\TRNAllies.cpp shared\SatelliteRtsHost.cpp shared\SatelliteFogHost.cpp shared\SatelliteMinimapHost.cpp"
set "SRC_VrvPrepare=shared\MapPreparation.cpp shared\PortableMapHost.cpp shared\MenuKeys.cpp shared\LoadBar.cpp shared\LoadingAnimation.cpp shared\EngineParallelScrap.cpp shared\EngineBuildFacing.cpp shared\SplashScreen.cpp shared\VrvLog.cpp shared\MeshLod.cpp shared\MeshOptimizerUnit.cpp"

set "FAILED="
for %%T in (%TARGETS%) do (
  if not defined SRC_%%T (
    echo ERROR: unknown DLL %%T
    exit /b 1
  )
  call :build_dll %%T "!SRC_%%T!" || set "FAILED=!FAILED! %%T"
)

echo.
if defined FAILED (
  echo FAILED:%FAILED%
  exit /b 1
)
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\New-BuildIdentity.ps1" -Mode Manifest -Config "%CONFIG%" -OutDir "%OUT%" -BuildId "%VRV_BUILD_ID%" -Timestamp "%VRV_BUILD_TS%" -GitRev "%VRV_GIT_REV%" || exit /b 1
echo Built into %OUT%:%TARGETS%
exit /b 0

:build_dll
set "NAME=%~1"
set "SRCS=%~2 shared\EngineApi.cpp shared\VideoEditingHost.cpp"
set "OBJ=%OUT%\obj\%NAME%"
if not exist "%OBJ%" mkdir "%OBJ%"
set "OBJS="
set "ERR="
pushd "%HERE%src"
for %%S in (%SRCS%) do (
  cl %CFLAGS% /Fo"%OBJ%\%%~nS.obj" /Fd"%OBJ%\vc.pdb" "%%S" || set "ERR=1"
  set "OBJS=!OBJS! "%OBJ%\%%~nS.obj""
)
popd
if defined ERR exit /b 1
link /nologo /DLL /MACHINE:X86 /SAFESEH /DYNAMICBASE /NXCOMPAT %LFLAGS_CFG% /OUT:"%OUT%\%NAME%.dll" /PDB:"%OUT%\%NAME%.pdb" /IMPLIB:"%OBJ%\%NAME%.lib" %OBJS% "%BZCC_DIR%\battlezone2.lib" || exit /b 1
exit /b 0
