@echo off
setlocal

set PRESET=%~1
if "%PRESET%"=="" set PRESET=embedfire-debug

set TARGET=%~2
if "%TARGET%"=="" set TARGET=STM32_Template.elf

set JLINK=JLink.exe
where %JLINK% >nul 2>nul
if errorlevel 1 (
  echo [ERROR] JLink.exe not found in PATH.
  echo Please install SEGGER J-Link and add it to PATH.
  exit /b 1
)

set ELF=%~dp0..\..\build\%PRESET%\boards\embedfire_stm32f429\%TARGET%
if not exist "%ELF%" (
  echo [ERROR] Firmware not found: %ELF%
  echo Run Build task first.
  exit /b 1
)

set SCRIPT=%TEMP%\jlink_flash_%RANDOM%.jlink
(
  echo device STM32F429IG
  echo si SWD
  echo speed 4000
  echo r
  echo halt
  echo loadfile "%ELF%"
  echo r
  echo g
  echo exit
) > "%SCRIPT%"

%JLINK% -NoGui 1 -CommandFile "%SCRIPT%"
set RC=%ERRORLEVEL%
del "%SCRIPT%" >nul 2>nul
exit /b %RC%
