@echo off
setlocal

rem One-click build for an updated Workshop item.
rem
rem   vrv_build_latest.bat        art, native DLLs if changed, package
rem   vrv_build_latest.bat full   force the native DLL rebuild too
rem
rem The upload folder is always dist\workshop\VRV and the archive dist\VRV.zip.
rem Old outputs are moved to dist\archive by the package builder. Nothing is
rem uploaded and no installed Workshop item is changed: choose the folder in
rem the BZ2 Uploader yourself.

set "HERE=%~dp0"
if not defined BZCC_DIR set "BZCC_DIR=V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R"
set "FORCE="
if /I "%~1"=="full" set "FORCE=-ForceDll"
if /I "%~1"=="dll" set "FORCE=-ForceDll"
if /I "%~1"=="nopackage" set "FORCE=-NoPackage"

echo VRV latest build
echo   game: %BZCC_DIR%
echo   upload folder: %HERE%dist\workshop\VRV
echo.

powershell -NoProfile -ExecutionPolicy Bypass -File "%HERE%tools\Build-Latest.ps1" %FORCE%
if errorlevel 1 (
    echo.
    echo BUILD FAILED. The previous dist\workshop\VRV and dist\VRV.zip were left intact.
    pause
    exit /b 1
)
echo.
echo Done. Choose the folder above in the BZ2 Uploader for item 3820486276.
endlocal
