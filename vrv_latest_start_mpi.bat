@echo off
setlocal

rem Sync the exact local Workshop payload, then open an Internet Create Game lobby.

set "GAME_DIR=V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R"
set "ITEM_ID=3820486276"
set "SOURCE=%~dp0dist\workshop\VRV"
set "TARGET=%GAME_DIR%\..\..\workshop\content\624970\%ITEM_ID%"
set "PS_SCRIPT=%~dp0tools\Start-VrvMpiWorkshop.ps1"

if not exist "%SOURCE%\%ITEM_ID%.cfg" (
    echo Source payload not found: %SOURCE%
    goto fail
)
if not exist "%GAME_DIR%\battlezone2.exe" (
    echo Game not found: %GAME_DIR%
    goto fail
)
if not exist "%PS_SCRIPT%" (
    echo MPI helper not found: %PS_SCRIPT%
    goto fail
)

tasklist /FI "IMAGENAME eq battlezone2.exe" 2>nul | find /I "battlezone2.exe" >nul
if not errorlevel 1 (
    echo Close Battlezone Combat Commander before testing.
    goto fail
)

echo Syncing local latest payload to Workshop item %ITEM_ID%...
robocopy "%SOURCE%" "%TARGET%" /MIR /R:2 /W:1 /NFL /NDL /NJH /NJS
if errorlevel 8 (
    echo Payload sync failed.
    goto fail
)

echo Opening VRV MPI lobby from the local latest payload...
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0tools\Save-MotionTrace.ps1"
if errorlevel 1 goto fail
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0tools\Initialize-VrvShellLabel.ps1" -BzDir "%GAME_DIR%" -ItemDir "%TARGET%"
if errorlevel 1 goto fail
powershell -NoProfile -ExecutionPolicy Bypass -File "%PS_SCRIPT%" -BzDir "%GAME_DIR%"
endlocal
exit /b 0

:fail
echo.
echo FAILED. Read the message above, then press a key.
pause >nul
endlocal
exit /b 1
