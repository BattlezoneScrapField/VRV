@echo off
rem Build the VRV mission DLLs for Battlezone Combat Commander (x86, MSVC v143).
rem
rem Usage: build.cmd [release^|debug] [dll ...]
rem   With no dll names every DLL is built: Strategy02 Instant deathmatch01 mpinstant StratCTF
rem
rem The DLLs carry the stock file names on purpose: maps pick their DLL by name
rem (dllName in the .bzn), and VRV ships as a config mod, so every player in a
rem game loads the same files and the names never collide with the stock ones.
rem
rem Environment overrides:
rem   BZCC_DIR  - required: BZCC folder holding ScriptUtils.h and battlezone2.lib
rem   VCVARS    - path to vcvars32.bat

setlocal EnableExtensions EnableDelayedExpansion
set "HERE=%~dp0"
set "CONFIG=%~1"
if "%CONFIG%"=="" set "CONFIG=release"
shift
set "TARGETS="
:collect
if not "%~1"=="" (
  set "TARGETS=!TARGETS! %~1"
  shift
  goto collect
)
if "%TARGETS%"=="" set "TARGETS=Strategy02 Instant deathmatch01 mpinstant StratCTF"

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

set "OUT=%HERE%build\%CONFIG%"

set "CFLAGS=/nologo /c /EHsc /W3 /Zi /GS /Gy /std:c++17 /permissive /Zc:wchar_t /Zc:forScope /Zc:inline /utf-8"
set "CFLAGS=%CFLAGS% /D WIN32 /D _WINDOWS /D _CRT_SECURE_NO_WARNINGS /D _CRT_NONSTDC_NO_DEPRECATE"
set "CFLAGS=%CFLAGS% /I "%BZCC_DIR%" /I "%HERE%src""
rem Lockstep multiplayer needs bit-identical float results on every machine.
set "CFLAGS=%CFLAGS% /fp:precise"
rem Static CRT: players may have an older VC++ redistributable than this toolset needs.
if /i "%CONFIG%"=="debug" (
  set "CFLAGS=%CFLAGS% /Od /MTd /D _DEBUG"
  set "LFLAGS_CFG=/DEBUG"
) else (
  set "CFLAGS=%CFLAGS% /O2 /Oy- /MT /D NDEBUG"
  set "LFLAGS_CFG=/DEBUG /OPT:REF /OPT:ICF"
)

set "SRC_Strategy02=strategy\VRVStrat.cpp shared\CpuDirector.cpp shared\AiDispatch.cpp shared\Portals.cpp shared\Attachments.cpp shared\WorldRules.cpp shared\Carriers.cpp shared\UnitOrders.cpp shared\PlayerRestore.cpp shared\MathUtils.cpp shared\DllBase.cpp shared\VrvLog.cpp shared\DLLUtils.cpp shared\StartingVehicles.cpp shared\TRNAllies.cpp"
set "SRC_Instant=instant\InstantMain.cpp instant\InstantMission.cpp shared\CpuDirector.cpp shared\AiDispatch.cpp shared\Portals.cpp shared\Attachments.cpp shared\WorldRules.cpp shared\Carriers.cpp shared\UnitOrders.cpp shared\MathUtils.cpp shared\DllBase.cpp shared\VrvLog.cpp shared\Taunts.cpp shared\TRNAllies.cpp"
set "SRC_deathmatch01=deathmatch\deathmatch01.cpp shared\DllBase.cpp shared\VrvLog.cpp shared\DLLUtils.cpp shared\PUPMgr.cpp shared\Taunts.cpp shared\Trace.cpp shared\TRNAllies.cpp"
set "SRC_mpinstant=mpinstant\MPInstant.cpp mpinstant\StratInstant.cpp shared\DllBase.cpp shared\VrvLog.cpp shared\DLLUtils.cpp shared\StartingVehicles.cpp shared\SubMission.cpp shared\Taunts.cpp shared\TRNAllies.cpp"
set "SRC_StratCTF=stratctf\stratctf.cpp shared\DllBase.cpp shared\VrvLog.cpp shared\DLLUtils.cpp shared\StartingVehicles.cpp shared\TRNAllies.cpp"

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
echo Built into %OUT%:%TARGETS%
exit /b 0

:build_dll
set "NAME=%~1"
set "SRCS=%~2"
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
