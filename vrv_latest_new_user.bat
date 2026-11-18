@echo off
setlocal

rem Test the exact local Workshop payload as a first-time player in the
rem reusable VRVNewUser profile. The profile is kept after the game exits, so
rem the imported settings can be seen on the next launch; delete it with
rem vrv_flush_new_user.bat. The normal VRV profile stays untouched.
rem Start-VrvNewUser.ps1 also prepares this profile's local Announcer voice
rem cache; it is per profile and is not part of the Workshop package.
rem
rem   vrv_latest_new_user.bat        open the main menu
rem   vrv_latest_new_user.bat fast   start the prepared game at once (/fast)
rem   vrv_latest_new_user.bat keep   keep the profile's settings when the
rem                                  package's first-start defaults changed
rem                                  (otherwise they are seeded again)
rem   vrv_latest_new_user.bat build  rebuild the whole package first; needed
rem                                  before an upload, not for a test run

set "GAME_DIR=V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R"
set "ITEM_ID=3820486276"
set "SOURCE=%~dp0dist\workshop\VRV"
set "TARGET=%GAME_DIR%\..\..\workshop\content\624970\%ITEM_ID%"
set "PS_SCRIPT=%~dp0tools\Start-VrvNewUser.ps1"
set "SYNC_SCRIPT=%~dp0tools\Sync-NewUserDefaults.ps1"
set "FAST="
if /I "%~1"=="fast" set "FAST=-Fast"
if /I "%~2"=="fast" set "FAST=-Fast"
if /I "%~3"=="fast" set "FAST=-Fast"
set "KEEP="
if /I "%~1"=="keep" set "KEEP=-KeepSettings"
if /I "%~2"=="keep" set "KEEP=-KeepSettings"
if /I "%~3"=="keep" set "KEEP=-KeepSettings"
set "BUILD="
if /I "%~1"=="build" set "BUILD=1"
if /I "%~2"=="build" set "BUILD=1"
if /I "%~3"=="build" set "BUILD=1"
set "DEFAULTS_ONLY="

if not exist "%SOURCE%\%ITEM_ID%.cfg" (
    echo Source payload not found: %SOURCE%
    goto fail
)
if not exist "%GAME_DIR%\battlezone2.exe" (
    echo Game not found: %GAME_DIR%
    goto fail
)
if not exist "%PS_SCRIPT%" (
    echo New-user helper not found: %PS_SCRIPT%
    goto fail
)
if not exist "%SYNC_SCRIPT%" (
    echo Defaults sync helper not found: %SYNC_SCRIPT%
    goto fail
)

tasklist /FI "IMAGENAME eq battlezone2.exe" 2>nul | find /I "battlezone2.exe" >nul
if not errorlevel 1 (
    echo Close Battlezone Combat Commander before testing.
    goto fail
)

rem Settings imported after the last package build are not in the payload
rem yet. A test needs only those defaults; a release needs the whole package.
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0tools\Test-DefaultsPackaged.ps1"
set "DEFAULTS_STATE=%errorlevel%"
if "%DEFAULTS_STATE%"=="0" goto sync
if not "%DEFAULTS_STATE%"=="3" goto fail
if defined BUILD goto package
echo The imported first-start defaults changed; syncing them into the test item...
echo (a full package build is only needed before an upload).
set "DEFAULTS_ONLY=1"
goto sync

:package
echo Building the package with the imported defaults first...
if not defined BZCC_DIR set "BZCC_DIR=%GAME_DIR%"
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0tools\Build-Latest.ps1"
if errorlevel 1 (
    echo Package build failed.
    goto fail
)

:sync
echo Syncing local latest payload to Workshop item %ITEM_ID%...
robocopy "%SOURCE%" "%TARGET%" /MIR /R:2 /W:1 /NFL /NDL /NJH /NJS
if errorlevel 8 (
    echo Payload sync failed.
    goto fail
)

rem Put the imported defaults over the mirrored payload (the upload folder and
rem its ZIP stay untouched) and clear any staging an interrupted build left.
powershell -NoProfile -ExecutionPolicy Bypass -File "%SYNC_SCRIPT%" -Target "%TARGET%"
if errorlevel 1 (
    echo Defaults sync failed.
    goto fail
)
if defined DEFAULTS_ONLY (
    echo The package itself was not rebuilt; run vrv_build_latest.bat
    echo before uploading the item to Steam.
)

if not exist "%TARGET%\VRV\vrv_defaults.list" (
    echo The installed item has no first-start defaults.
    echo Run vrv_import_current_as_defaults.bat, build.cmd native and
    echo New-WorkshopRelease.ps1 first.
    goto fail
)

echo Starting VRV with the reusable VRVNewUser profile...
powershell -NoProfile -ExecutionPolicy Bypass -File "%PS_SCRIPT%" -GameDir "%GAME_DIR%" -ItemId "%ITEM_ID%" %FAST% %KEEP%
if errorlevel 1 goto fail
endlocal
exit /b 0

:fail
echo.
echo FAILED. Read the message above, then press a key.
pause >nul
endlocal
exit /b 1
