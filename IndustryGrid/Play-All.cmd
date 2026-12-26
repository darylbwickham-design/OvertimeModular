@echo off
powershell.exe -NoProfile -ExecutionPolicy RemoteSigned -File "%~dp0Launch.ps1" -Full
if errorlevel 1 pause
