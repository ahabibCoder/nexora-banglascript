@echo off
setlocal
echo ========================================================
echo    NEXORA BanglaScript — Windows Installer
echo ========================================================
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0install.ps1"
if %ERRORLEVEL% NEQ 0 (
    echo.
    echo [ERROR] Installation failed with exit code %ERRORLEVEL%.
    pause
    exit /b %ERRORLEVEL%
)
pause
