@echo off
title Artbyrobot ESC Firmware Build

set "KEILBIN=C:\Keil_v5\C51\BIN"

cd /d "F:\desktop\websites\artbyrobot\microcontroller code"

echo.
echo ========================================
echo   ARTBYROBOT ESC FIRMWARE BUILD
echo ========================================
echo.

echo [1/4] Creating C source copy...
copy /Y "ESC code for robot.cpp" "ESC_code_for_robot.c"
if errorlevel 1 goto ERROR

echo.
echo [2/4] Compiling C source with Keil C51...
"%KEILBIN%\C51.exe" ESC_code_for_robot.c
if errorlevel 1 goto ERROR

echo.
echo Compiler stage completed successfully.

echo.
echo [3/4] Linking object file with Keil BL51...
"%KEILBIN%\BL51.exe" ESC_code_for_robot.OBJ TO ESC_code_for_robot.ABS CODE(0x0000-0x3FFF) XDATA(0x0000-0x07FF)
if errorlevel 1 goto ERROR

echo.
echo [4/4] Converting absolute object file to Intel HEX...
"%KEILBIN%\OH51.exe" ESC_code_for_robot.ABS
if errorlevel 1 goto ERROR

echo.
echo ========================================
echo   FIRMWARE BUILD COMPLETED SUCCESSFULLY
echo ========================================
echo.
echo Intel HEX file: ESC_code_for_robot.HEX
echo Absolute object file: ESC_code_for_robot.ABS
echo Memory map file: ESC_code_for_robot.M51
pause
exit /b 0

:ERROR
echo.
echo BUILD FAILED. See the error messages above.
pause
exit /b 1