@echo off
setlocal

rem Test the exact local Workshop payload that will be uploaded:
rem vrv\dist\workshop\VRV -> the installed Workshop item folder.
rem Run Steam in Offline Mode first if Steam keeps replacing the files.

set "GAME_DIR=V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R"
set "ITEM_ID=3820486276"
set "SOURCE=%~dp0dist\workshop\VRV"
set "TARGET=%GAME_DIR%\..\..\workshop\content\624970\%ITEM_ID%"

if not exist "%SOURCE%\%ITEM_ID%.cfg" (
    echo Source payload not found: %SOURCE%
    exit /b 1
)
if not exist "%GAME_DIR%\battlezone2.exe" (
    echo Game not found: %GAME_DIR%
    exit /b 1
)

tasklist /FI "IMAGENAME eq battlezone2.exe" 2>nul | find /I "battlezone2.exe" >nul
if not errorlevel 1 (
    echo Close Battlezone Combat Commander before testing.
    exit /b 1
)

powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0tools\Prepare-LocalCombatSounds.ps1"
if errorlevel 1 exit /b 1

echo Syncing local latest payload to Workshop item %ITEM_ID%...
robocopy "%SOURCE%" "%TARGET%" /MIR /R:2 /W:1 /NFL /NDL /NJH /NJS
if errorlevel 8 (
    echo Payload sync failed.
    exit /b 1
)

echo Starting VRV from the local latest payload...
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0tools\Initialize-VrvShellLabel.ps1" -BzDir "%GAME_DIR%" -ItemDir "%TARGET%"
if errorlevel 1 exit /b 1
set "STEAM_EXE=V:\__STORE_V\_SOFT\Steam\steam.exe"
if exist "%STEAM_EXE%" (
    start "" "%STEAM_EXE%" -applaunch 624970 /nointro
) else (
    start /D "%GAME_DIR%" "" "%GAME_DIR%\battlezone2.exe" /nointro
)
endlocal
