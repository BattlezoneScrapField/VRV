@echo off
setlocal

rem Import the active VRV profile's settings as the Workshop first-start defaults.
rem The profile is only read. Every setting and appearance choice is copied:
rem UserPrefs, VRV-* files, VRV Menu values and pools, crosshair/radar/extras,
rem Announcer/Killfeed text, Runtime colours and fonts. Maps, saves, pilots,
rem WAVs, logs and caches are not copied.

set "PS_SCRIPT=%~dp0tools\Import-CurrentAsDefaults.ps1"
if not exist "%PS_SCRIPT%" (
    echo Defaults importer not found: %PS_SCRIPT%
    exit /b 1
)

powershell -NoProfile -ExecutionPolicy Bypass -File "%PS_SCRIPT%" %*
if errorlevel 1 exit /b 1
endlocal
