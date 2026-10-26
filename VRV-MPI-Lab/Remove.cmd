@echo off
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0..\tools\Manage-MpiLab.ps1" -Action Remove
set "VRV_LAB_EXIT=%ERRORLEVEL%"
if not "%VRV_LAB_EXIT%"=="0" pause
exit /b %VRV_LAB_EXIT%
