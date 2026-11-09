@echo off
setlocal

rem Edit a map without its mission script.
rem
rem Drag a .bzn, .ter or .trn file onto this file, or run:
rem   vrv_edit_latest.bat "C:\path\to\map.bzn"
rem
rem The game starts in the map editor with -startedit (the editor is open
rem before the first turn) and -noscript (the map's mission DLL is not run),
rem so no recyclers, bases or mission objects are spawned while editing.
rem This is the same launch the map-making guides recommend for editing.

if "%~1"=="" (
    echo Drag a .bzn, .ter or .trn file onto this file, or pass its path:
    echo   vrv_edit_latest.bat "C:\path\to\map.bzn"
    pause
    exit /b 1
)

set "MAP=%~f1"
if not exist "%MAP%" (
    echo Map file not found: %MAP%
    pause
    exit /b 1
)

set "GAME_DIR=V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R"
set "ITEM_ID=3820486276"
set "SOURCE=%~dp0dist\workshop\VRV"
set "TARGET=%GAME_DIR%\..\..\workshop\content\624970\%ITEM_ID%"

if not exist "%SOURCE%\%ITEM_ID%.cfg" (
    echo Source payload not found: %SOURCE%
    pause
    exit /b 1
)
if not exist "%GAME_DIR%\battlezone2.exe" (
    echo Game not found: %GAME_DIR%
    pause
    exit /b 1
)

tasklist /FI "IMAGENAME eq battlezone2.exe" 2>nul | find /I "battlezone2.exe" >nul
if not errorlevel 1 (
    echo Close Battlezone Combat Commander before starting the editor.
    pause
    exit /b 1
)

echo Syncing local latest payload to Workshop item %ITEM_ID%...
robocopy "%SOURCE%" "%TARGET%" /MIR /R:2 /W:1 /NFL /NDL /NJH /NJS
if errorlevel 8 (
    echo Payload sync failed.
    pause
    exit /b 1
)

echo Starting the editor without mission scripts: %MAP%
set "STEAM_EXE=V:\__STORE_V\_SOFT\Steam\steam.exe"
if exist "%STEAM_EXE%" (
    start "" "%STEAM_EXE%" -applaunch 624970 /nointro /startedit /noscript "%MAP%"
) else (
    start /D "%GAME_DIR%" "" "%GAME_DIR%\battlezone2.exe" /nointro /startedit /noscript "%MAP%"
)
endlocal
