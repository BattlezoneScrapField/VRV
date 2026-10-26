@echo off
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0..\tools\Manage-MpiLab.ps1" -Action SteamB
if errorlevel 1 pause
