@echo off
powershell.exe -NoProfile -ExecutionPolicy RemoteSigned -File "%~dp0Launch.ps1"
if errorlevel 1 pause
