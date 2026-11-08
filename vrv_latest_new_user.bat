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

set "GAME_DIR=V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R"
set "ITEM_ID=3820486276"
set "SOURCE=%~dp0dist\workshop\VRV"
set "TARGET=%GAME_DIR%\..\..\workshop\content\624970\%ITEM_ID%"
set "PS_SCRIPT=%~dp0tools\Start-VrvNewUser.ps1"
set "FAST="
if /I "%~1"=="fast" set "FAST=-Fast"

if not exist "%SOURCE%\%ITEM_ID%.cfg" (
    echo Source payload not found: %SOURCE%
    exit /b 1
)
if not exist "%GAME_DIR%\battlezone2.exe" (
    echo Game not found: %GAME_DIR%
    exit /b 1
)
if not exist "%PS_SCRIPT%" (
    echo New-user helper not found: %PS_SCRIPT%
    exit /b 1
)

tasklist /FI "IMAGENAME eq battlezone2.exe" 2>nul | find /I "battlezone2.exe" >nul
if not errorlevel 1 (
    echo Close Battlezone Combat Commander before testing.
    exit /b 1
)

echo Syncing local latest payload to Workshop item %ITEM_ID%...
robocopy "%SOURCE%" "%TARGET%" /MIR /R:2 /W:1 /NFL /NDL /NJH /NJS
if errorlevel 8 (
    echo Payload sync failed.
    exit /b 1
)

if not exist "%TARGET%\VRV\vrv_defaults.list" (
    echo The installed item has no first-start defaults.
    echo Run vrv_import_current_as_defaults.bat, build.cmd native and
    echo New-WorkshopRelease.ps1 first.
    exit /b 1
)

echo Starting VRV with the reusable VRVNewUser profile...
powershell -NoProfile -ExecutionPolicy Bypass -File "%PS_SCRIPT%" -GameDir "%GAME_DIR%" -ItemId "%ITEM_ID%" %FAST%
if errorlevel 1 exit /b 1
endlocal
