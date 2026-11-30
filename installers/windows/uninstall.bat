@echo off
setlocal
echo ========================================================
echo    NEXORA BanglaScript — Windows Uninstaller
echo ========================================================
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0uninstall.ps1"
pause
