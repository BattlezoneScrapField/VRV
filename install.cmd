@echo off
setlocal
rem Close Battlezone Combat Commander first. Steam is used to find the game.
rem Example: install.cmd -BzDir "D:\SteamLibrary\steamapps\common\BZ2R"
"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass -File "%~dp0install.ps1" %*
set "VRV_RESULT=%ERRORLEVEL%"
echo.
if not "%VRV_RESULT%"=="0" echo VRV installation FAILED. Read the error above.
pause
exit /b %VRV_RESULT%
