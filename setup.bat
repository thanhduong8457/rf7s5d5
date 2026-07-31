@echo off
setlocal EnableExtensions DisableDelayedExpansion

set "PERSIST=0"
if /I "%~1"=="--persist" (
    set "PERSIST=1"
) else if not "%~1"=="" (
    echo Usage: call setup.bat [--persist]
    echo.
    echo   Default:   configure the current cmd.exe session.
    echo   --persist: also save discovered tool variables for future sessions.
    exit /b 2
)

echo Discovering TB-S5D5 development tools...

call :find_command cmake.exe CMAKE_EXE
if not defined CMAKE_EXE (
    call :fail "CMake 3.24 or newer was not found on PATH."
    exit /b 1
)
call :find_command ninja.exe NINJA_EXE
if not defined NINJA_EXE (
    call :fail "Ninja was not found on PATH."
    exit /b 1
)

call :find_arm_toolchain
if not defined SELECTED_ARM_ROOT (
    call :fail "Compatible Arm GNU tools were not found. Install SSP GCC 10.3+ or set ARM_GCC_ROOT."
    exit /b 1
)
set "ARM_GCC_ROOT=%SELECTED_ARM_ROOT%"
set "ARM_GDB_PATH=%ARM_GCC_ROOT%\arm-none-eabi-gdb.exe"
if not exist "%ARM_GDB_PATH%" (
    call :fail "arm-none-eabi-gdb.exe is missing from %ARM_GCC_ROOT%."
    exit /b 1
)

call :find_openocd
if not defined OPENOCD_PATH (
    call :fail "OpenOCD was not found. Install xPack OpenOCD or set OPENOCD_PATH."
    exit /b 1
)

call :find_jlink
if not defined JLINK_EXE (
    call :fail "JLink.exe was not found. Install SEGGER J-Link or set JLINK_EXE."
    exit /b 1
)
if not defined JLINK_GDB_SERVER_PATH (
    call :fail "JLinkGDBServerCL.exe was not found. Set JLINK_GDB_SERVER_PATH."
    exit /b 1
)

for %%I in ("%CMAKE_EXE%") do set "CMAKE_BIN=%%~dpI"
for %%I in ("%NINJA_EXE%") do set "NINJA_BIN=%%~dpI"
for %%I in ("%OPENOCD_PATH%") do set "OPENOCD_BIN=%%~dpI"
for %%I in ("%JLINK_EXE%") do set "JLINK_BIN=%%~dpI"
set "UPDATED_PATH=%ARM_GCC_ROOT%;%CMAKE_BIN%;%NINJA_BIN%;%OPENOCD_BIN%;%JLINK_BIN%;%PATH%"

"%CMAKE_EXE%" --version >nul 2>&1
if errorlevel 1 (
    call :fail "CMake could not be executed."
    exit /b 1
)
"%NINJA_EXE%" --version >nul 2>&1
if errorlevel 1 (
    call :fail "Ninja could not be executed."
    exit /b 1
)
"%ARM_GCC_ROOT%\arm-none-eabi-gcc.exe" --version >nul 2>&1
if errorlevel 1 (
    call :fail "Arm GCC could not be executed."
    exit /b 1
)
"%ARM_GDB_PATH%" --version >nul 2>&1
if errorlevel 1 (
    call :fail "Arm GDB could not be executed."
    exit /b 1
)
"%OPENOCD_PATH%" --version >nul 2>&1
if errorlevel 1 (
    call :fail "OpenOCD could not be executed."
    exit /b 1
)

if "%PERSIST%"=="1" (
    echo Saving user environment variables...
    call :persist_variable ARM_GCC_ROOT "%ARM_GCC_ROOT%"
    if errorlevel 1 exit /b 1
    call :persist_variable ARM_GDB_PATH "%ARM_GDB_PATH%"
    if errorlevel 1 exit /b 1
    call :persist_variable OPENOCD_PATH "%OPENOCD_PATH%"
    if errorlevel 1 exit /b 1
    if defined OPENOCD_SCRIPTS call :persist_variable OPENOCD_SCRIPTS "%OPENOCD_SCRIPTS%"
    if errorlevel 1 exit /b 1
    call :persist_variable JLINK_EXE "%JLINK_EXE%"
    if errorlevel 1 exit /b 1
    call :persist_variable JLINK_GDB_SERVER_PATH "%JLINK_GDB_SERVER_PATH%"
    if errorlevel 1 exit /b 1
)

echo.
echo Tool environment is ready:
echo   CMake:          %CMAKE_EXE%
echo   Ninja:          %NINJA_EXE%
echo   ARM_GCC_ROOT:   %ARM_GCC_ROOT%  ^(GCC %ARM_GCC_VERSION%^)
echo   ARM_GDB_PATH:   %ARM_GDB_PATH%
echo   OPENOCD_PATH:   %OPENOCD_PATH%
if defined OPENOCD_SCRIPTS echo   OPENOCD_SCRIPTS:%OPENOCD_SCRIPTS%
echo   JLINK_EXE:      %JLINK_EXE%
echo   J-Link GDB:     %JLINK_GDB_SERVER_PATH%
if "%PERSIST%"=="1" echo   Persistent variables were saved for future processes.
echo.
echo Build Debug:   powershell -File build.ps1 -Configuration Debug
echo Build Release: powershell -File build.ps1 -Configuration Release
echo Flash Release: powershell -File flash.ps1 -Configuration Release
echo Launch VS Code from this shell with: code .

endlocal & (
    set "ARM_GCC_ROOT=%ARM_GCC_ROOT%"
    set "ARM_GDB_PATH=%ARM_GDB_PATH%"
    set "OPENOCD_PATH=%OPENOCD_PATH%"
    set "OPENOCD_SCRIPTS=%OPENOCD_SCRIPTS%"
    set "JLINK_EXE=%JLINK_EXE%"
    set "JLINK_GDB_SERVER_PATH=%JLINK_GDB_SERVER_PATH%"
    set "PATH=%UPDATED_PATH%"
    set "RF7S5D5_TOOLS_READY=1"
)
exit /b 0

:find_command
set "%~2="
for /f "delims=" %%I in ('where %~1 2^>nul') do if not defined %~2 set "%~2=%%~fI"
exit /b 0

:find_arm_toolchain
set "SELECTED_ARM_ROOT="
set "ARM_GCC_VERSION="
if defined ARM_GCC_ROOT call :try_arm_root "%ARM_GCC_ROOT%"
if not defined SELECTED_ARM_ROOT (
    for /d %%E in ("C:\Renesas\Synergy\e2studio_*") do (
        for /d %%G in ("%%~fE\toolchains\gcc_arm\*") do if not defined SELECTED_ARM_ROOT call :try_arm_root "%%~fG\bin"
    )
)
if not defined SELECTED_ARM_ROOT (
    for /f "delims=" %%I in ('where arm-none-eabi-gcc.exe 2^>nul') do if not defined SELECTED_ARM_ROOT call :try_arm_root "%%~dpI"
)
exit /b 0

:try_arm_root
if not exist "%~1\arm-none-eabi-gcc.exe" exit /b 0
if not exist "%~1\arm-none-eabi-gdb.exe" exit /b 0
set "CANDIDATE_GCC_VERSION="
set "GCC_VERSION_FILE=%TEMP%\rf7s5d5-gcc-version-%RANDOM%.txt"
"%~1\arm-none-eabi-gcc.exe" -dumpfullversion -dumpversion >"%GCC_VERSION_FILE%" 2>nul
if exist "%GCC_VERSION_FILE%" set /p "CANDIDATE_GCC_VERSION=" <"%GCC_VERSION_FILE%"
if exist "%GCC_VERSION_FILE%" del /q "%GCC_VERSION_FILE%" >nul 2>&1
if not defined CANDIDATE_GCC_VERSION exit /b 0
set "GCC_MAJOR="
set "GCC_MINOR="
for /f "tokens=1,2 delims=." %%A in ("%CANDIDATE_GCC_VERSION%") do (
    set "GCC_MAJOR=%%A"
    set "GCC_MINOR=%%B"
)
if not defined GCC_MAJOR exit /b 0
if not defined GCC_MINOR exit /b 0
if %GCC_MAJOR% GTR 10 goto :accept_arm_root
if %GCC_MAJOR% EQU 10 if %GCC_MINOR% GEQ 3 goto :accept_arm_root
exit /b 0

:accept_arm_root
set "SELECTED_ARM_ROOT=%~1"
if "%SELECTED_ARM_ROOT:~-1%"=="\" set "SELECTED_ARM_ROOT=%SELECTED_ARM_ROOT:~0,-1%"
set "ARM_GCC_VERSION=%CANDIDATE_GCC_VERSION%"
exit /b 0

:find_openocd
set "SELECTED_OPENOCD="
if defined OPENOCD_PATH if exist "%OPENOCD_PATH%" set "SELECTED_OPENOCD=%OPENOCD_PATH%"
if not defined SELECTED_OPENOCD call :find_command openocd.exe SELECTED_OPENOCD
if not defined SELECTED_OPENOCD (
    for /d %%P in ("%LOCALAPPDATA%\Microsoft\WinGet\Packages\xpack-dev-tools.openocd-xpack_*") do (
        for /d %%V in ("%%~fP\xpack-openocd-*") do if exist "%%~fV\bin\openocd.exe" set "SELECTED_OPENOCD=%%~fV\bin\openocd.exe"
    )
)
if not defined SELECTED_OPENOCD if exist "%USERPROFILE%\scoop\apps\openocd\current\bin\openocd.exe" set "SELECTED_OPENOCD=%USERPROFILE%\scoop\apps\openocd\current\bin\openocd.exe"
if not defined SELECTED_OPENOCD if exist "C:\Program Files\OpenOCD\bin\openocd.exe" set "SELECTED_OPENOCD=C:\Program Files\OpenOCD\bin\openocd.exe"
if defined SELECTED_OPENOCD for %%I in ("%SELECTED_OPENOCD%") do set "OPENOCD_PATH=%%~fI"
set "OPENOCD_SCRIPTS="
if defined OPENOCD_PATH call :set_openocd_scripts
exit /b 0

:set_openocd_scripts
set "OPENOCD_ROOT="
for %%I in ("%OPENOCD_PATH%") do for %%R in ("%%~dpI..") do set "OPENOCD_ROOT=%%~fR"
if exist "%OPENOCD_ROOT%\openocd\scripts" set "OPENOCD_SCRIPTS=%OPENOCD_ROOT%\openocd\scripts"
if not defined OPENOCD_SCRIPTS if exist "%OPENOCD_ROOT%\share\openocd\scripts" set "OPENOCD_SCRIPTS=%OPENOCD_ROOT%\share\openocd\scripts"
exit /b 0

:find_jlink
set "SELECTED_JLINK="
set "SELECTED_JLINK_GDB="
if defined JLINK_EXE if exist "%JLINK_EXE%" set "SELECTED_JLINK=%JLINK_EXE%"
if defined JLINK_GDB_SERVER_PATH if exist "%JLINK_GDB_SERVER_PATH%" set "SELECTED_JLINK_GDB=%JLINK_GDB_SERVER_PATH%"
if not defined SELECTED_JLINK call :find_command JLink.exe SELECTED_JLINK
if not defined SELECTED_JLINK (
    for /d %%D in ("%ProgramFiles%\SEGGER\JLink_*") do if exist "%%~fD\JLink.exe" set "SELECTED_JLINK=%%~fD\JLink.exe"
)
if not defined SELECTED_JLINK (
    for /d %%D in ("%ProgramFiles(x86)%\SEGGER\JLink_*") do if exist "%%~fD\JLink.exe" set "SELECTED_JLINK=%%~fD\JLink.exe"
)
if defined SELECTED_JLINK (
    for %%I in ("%SELECTED_JLINK%") do (
        set "JLINK_EXE=%%~fI"
        if not defined SELECTED_JLINK_GDB if exist "%%~dpIJLinkGDBServerCL.exe" set "SELECTED_JLINK_GDB=%%~dpIJLinkGDBServerCL.exe"
    )
)
if not defined SELECTED_JLINK_GDB call :find_command JLinkGDBServerCL.exe SELECTED_JLINK_GDB
if defined SELECTED_JLINK_GDB for %%I in ("%SELECTED_JLINK_GDB%") do set "JLINK_GDB_SERVER_PATH=%%~fI"
exit /b 0

:persist_variable
setx %~1 "%~2" >nul
if errorlevel 1 (
    call :fail "Could not persist %~1."
    exit /b 1
)
exit /b 0

:fail
echo ERROR: %~1 1>&2
exit /b 1