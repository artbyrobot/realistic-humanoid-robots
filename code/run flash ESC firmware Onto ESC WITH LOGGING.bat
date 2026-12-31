@echo off
cd /d "%~dp0"
powershell -NoProfile -Command "& '.\Flash ESC Firmware Onto ESC.exe' 2>&1 | Tee-Object -FilePath '.\console-output-of-Flash-ESC-Firmware-Onto-ESC-exe-output.txt'"
pause