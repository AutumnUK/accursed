@echo off
setlocal EnableExtensions EnableDelayedExpansion
title Game Boy Compile Script V1

rem Always run from the folder containing this .bat file.
pushd "%~dp0"

rem -----------------------------------------------------------------
rem CONFIGURATION
rem Update EMULATOR_EXE to the full path of your emulator.
rem Example: set "EMULATOR_EXE=C:\Emulators\SameBoy\sameboy.exe"
rem Leave it blank if you do not want the run option to launch a program.
rem -----------------------------------------------------------------
set "EMULATOR_EXE=Tools\bgb\bgb.exe"

set "GBDK_LCC=Tools\gbdk_win\bin\lcc.exe"
set "ROM=Build\game.gb"

echo.
echo GAMEBOY COMPILE SCRIPT V1
echo =========================
echo.

rem Check that the compiler exists.
if not exist "%GBDK_LCC%" (
    echo ERROR: GBDK compiler not found:
    echo "%GBDK_LCC%"
    echo.
    echo Check the GBDK_LCC path near the top of this file.
    goto :END
)

rem Remove old build files.
echo Checking for and removing old builds...
if not exist "Build" mkdir "Build"
del /q "Build\*" >nul 2>&1
for /d %%D in ("Build\*") do rd /s /q "%%~fD"

rem Collect source files. This expands the wildcards in Windows CMD.
set "SOURCES="
for %%F in ("src\*.c" "src\res\*.c") do (
    if exist "%%~fF" set SOURCES=!SOURCES! "%%~fF"
)

if not defined SOURCES (
    echo ERROR: No C source files found in src or src\res.
    goto :END
)

rem Compile the ROM.
echo Building game...
echo.
call "%GBDK_LCC%" -o "%ROM%" !SOURCES! -Wall

rem Check whether the ROM was created.
if not exist "%ROM%" (
    echo.
    echo ERROR: Game failed to compile.
    goto :END
)

echo.
echo Build complete.
echo.

choice /c YN /n /m "Run the game? (Y/N): "
if errorlevel 2 goto :SKIPRUN

echo.
echo Running game...

if not exist "%EMULATOR_EXE%" (
    echo ERROR: Emulator not found:
    echo "%EMULATOR_EXE%"
    echo.
    echo Edit EMULATOR_EXE near the top of this .bat file.
    goto :END
)

start "" "%EMULATOR_EXE%" "%ROM%"
goto :END

:SKIPRUN
echo.
echo Don't forget to test any changes.

:END
echo.
popd
pause
endlocal
