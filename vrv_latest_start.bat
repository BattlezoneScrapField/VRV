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
    goto fail
)
if not exist "%GAME_DIR%\battlezone2.exe" (
    echo Game not found: %GAME_DIR%
    goto fail
)

tasklist /FI "IMAGENAME eq battlezone2.exe" 2>nul | find /I "battlezone2.exe" >nul
if not errorlevel 1 (
    echo Close Battlezone Combat Commander before testing.
    goto fail
)

powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0tools\Prepare-LocalCombatSounds.ps1"
if errorlevel 1 goto fail

echo Syncing local latest payload to Workshop item %ITEM_ID%...
robocopy "%SOURCE%" "%TARGET%" /MIR /R:2 /W:1 /NFL /NDL /NJH /NJS
if errorlevel 8 (
    echo Payload sync failed.
    goto fail
)

echo Starting VRV from the local latest payload...
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0tools\Initialize-VrvShellLabel.ps1" -BzDir "%GAME_DIR%" -ItemDir "%TARGET%"
if errorlevel 1 goto fail
set "STEAM_EXE=V:\__STORE_V\_SOFT\Steam\steam.exe"
if exist "%STEAM_EXE%" (
    start "" "%STEAM_EXE%" -applaunch 624970 /nointro
) else (
    start /D "%GAME_DIR%" "" "%GAME_DIR%\battlezone2.exe" /nointro
)
endlocal
exit /b 0

:fail
echo.
echo FAILED. Read the message above, then press a key.
pause >nul
endlocal
exit /b 1
