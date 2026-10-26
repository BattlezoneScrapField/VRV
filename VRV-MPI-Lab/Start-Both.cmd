@echo off
setlocal
set "VRV_MPI_PS=%ProgramFiles%\PowerShell\7\pwsh.exe"
if not exist "%VRV_MPI_PS%" (
    set "VRV_MPI_PS=%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe"
    rem pwsh-to-cmd-to-WindowsPowerShell can inherit incompatible module paths.
    set "PSModulePath=%SystemRoot%\System32\WindowsPowerShell\v1.0\Modules;%ProgramFiles%\WindowsPowerShell\Modules"
)
"%VRV_MPI_PS%" -NoProfile -ExecutionPolicy Bypass -File "%~dp0..\tools\Start-MpiPair.ps1"
if errorlevel 1 (
    pause
    exit /b 1
)
