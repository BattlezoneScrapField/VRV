@echo off
rem The game is 32-bit: the 32-bit PowerShell writes its hang dump as a 32-bit one.
"%SystemRoot%\SysWOW64\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass -File "%~dp0tools\VrvWatchdog.ps1" %*
