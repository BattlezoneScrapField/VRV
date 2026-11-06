@echo off
setlocal

rem Test the exact local Workshop payload as a first-time player:
rem a throwaway VRVNewUser profile is deleted when the game exits, while the
rem normal VRV profile stays untouched.

set "GAME_DIR=V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R"
set "ITEM_ID=3820486276"
set "SOURCE=%~dp0dist\workshop\VRV"
set "TARGET=%GAME_DIR%\..\..\workshop\content\624970\%ITEM_ID%"
set "PS_SCRIPT=%~dp0tools\Start-VrvNewUser.ps1"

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

echo Starting VRV with the throwaway VRVNewUser profile...
powershell -NoProfile -ExecutionPolicy Bypass -File "%PS_SCRIPT%" -GameDir "%GAME_DIR%" -ItemId "%ITEM_ID%"
if errorlevel 1 exit /b 1
endlocal
