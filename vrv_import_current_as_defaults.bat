@echo off
setlocal

rem Import the active VRV profile's settings as the Workshop first-start defaults.
rem The profile is only read. Every setting and appearance choice is copied:
rem UserPrefs, VRV-* files, the whole VRV Menu folder (values, presets, pools and
rem generated pages), crosshair/radar/extras/boxes, the current splash,
rem Announcer/Killfeed text, Runtime colours and fonts. Maps, saves, pilots,
rem WAVs, logs and caches are not copied. Rebuild and repackage afterwards.

set "PS_SCRIPT=%~dp0tools\Import-CurrentAsDefaults.ps1"
if not exist "%PS_SCRIPT%" (
    echo Defaults importer not found: %PS_SCRIPT%
    exit /b 1
)

powershell -NoProfile -ExecutionPolicy Bypass -File "%PS_SCRIPT%" %*
if errorlevel 1 exit /b 1

if not exist "%~dp0mod\Data\vrv_defaults.list" (
    echo Defaults manifest not written: %~dp0mod\Data\vrv_defaults.list
    exit /b 1
)
set "COUNT=0"
for %%F in ("%~dp0mod\Data\vrv_defaults_*.bin") do set /a COUNT+=1
echo Imported %COUNT% settings files into mod\Data.
echo Next: vrv_build_latest.bat (the imported files are already in mod\Data).
endlocal
