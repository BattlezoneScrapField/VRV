@echo off
setlocal
rem Removes VRV from Battlezone Combat Commander. Close the game first.
"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass -File "%~dp0install.ps1" -Uninstall %*
set "VRV_RESULT=%ERRORLEVEL%"
echo.
if not "%VRV_RESULT%"=="0" echo VRV removal FAILED. Read the error above.
pause
exit /b %VRV_RESULT%
