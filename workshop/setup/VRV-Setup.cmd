@echo off
setlocal
rem VRV Setup: makes VRV's skirmish maps, AI settings and keys from your
rem installed VSR files. Runs from any folder: it finds Steam, the game and
rem the VRV and VSR Workshop items by itself. Close the game first. Run again
rem after a VRV or VSR update.
rem Example: VRV-Setup.cmd -BzDir "D:\SteamLibrary\steamapps\common\BZ2R"
"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass -File "%~dp0VRV-Setup.ps1" %*
set "VRV_RESULT=%ERRORLEVEL%"
echo.
if not "%VRV_RESULT%"=="0" echo VRV Setup FAILED. Read the error above.
pause
exit /b %VRV_RESULT%
