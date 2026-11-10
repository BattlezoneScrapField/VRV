@echo off
setlocal

rem Delete the reusable VRVNewUser profile created by vrv_latest_new_user.bat,
rem and restore the installed item config if a test was interrupted. The normal
rem VRV profile is never touched.

set "GAME_DIR=V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R"
set "ITEM_ID=3820486276"
set "PS_SCRIPT=%~dp0tools\Remove-VrvNewUser.ps1"

if not exist "%PS_SCRIPT%" (
    echo New-user cleanup helper not found: %PS_SCRIPT%
    goto fail
)

powershell -NoProfile -ExecutionPolicy Bypass -File "%PS_SCRIPT%" -GameDir "%GAME_DIR%" -ItemId "%ITEM_ID%"
if errorlevel 1 goto fail
endlocal
exit /b 0

:fail
echo.
echo FAILED. Read the message above, then press a key.
pause >nul
endlocal
exit /b 1
