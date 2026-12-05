@echo off
setlocal EnableExtensions
cd /d "%~dp0"

rem Generate a Visual Studio solution for 2022 or 2026.
rem   BuildProjectFiles.bat          newest installed of Visual Studio 2022 or 2026
rem   BuildProjectFiles.bat 2022     Visual Studio 17 2022  -> cmake-build-2022\LotusAdventureC.sln
rem   BuildProjectFiles.bat 2026     Visual Studio 18 2026  -> cmake-build-2026\LotusAdventureC.slnx
rem Visual Studio 2026 projects require CMake 4.2 or newer.
rem vswhere lives under "Program Files (x86)". Keep that path out of parenthesized
rem blocks, or cmd treats the "(x86)" as the end of the block.

set "YEAR=%~1"
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "VS_OUT=%TEMP%\lotus-vswhere.txt"

if "%YEAR%"=="" goto :detect
if /I "%YEAR%"=="2022" goto :run
if /I "%YEAR%"=="2026" goto :run
echo Usage: %~nx0 [2022^|2026]
exit /b 1

:detect
set "YEAR="
if not exist "%VSWHERE%" goto :no_vs
"%VSWHERE%" -products * -prerelease -version "[18.0,19.0)" -property installationPath > "%VS_OUT%"
for /f "usebackq delims=" %%I in ("%VS_OUT%") do set "YEAR=2026"
if defined YEAR goto :cleanup_and_run
"%VSWHERE%" -products * -prerelease -version "[17.0,18.0)" -property installationPath > "%VS_OUT%"
for /f "usebackq delims=" %%I in ("%VS_OUT%") do set "YEAR=2022"
if defined YEAR goto :cleanup_and_run

:no_vs
if exist "%VS_OUT%" del "%VS_OUT%"
echo No Visual Studio 2022 or 2026 installation was found.
echo Pass 2022 or 2026 if Visual Studio is installed somewhere vswhere does not search.
exit /b 1

:cleanup_and_run
if exist "%VS_OUT%" del "%VS_OUT%"

:run
if /I not "%YEAR%"=="2026" goto :set_2022
call :require_cmake_42
if errorlevel 1 exit /b 1
set "PRESET=vs2026"
goto :configure

:set_2022
set "PRESET=vs2022"

:configure
echo Configuring %PRESET%
cmake --preset %PRESET%
if errorlevel 1 exit /b 1
echo.
if /I "%YEAR%"=="2026" (
	echo Open cmake-build-2026\LotusAdventureC.slnx
) else (
	echo Open cmake-build-2022\LotusAdventureC.sln
)
exit /b 0

:require_cmake_42
for /f "tokens=3" %%V in ('cmake --version') do (
	set "CMAKE_VER=%%V"
	goto :check_ver
)
echo cmake was not found on PATH.
exit /b 1

:check_ver
for /f "tokens=1,2 delims=." %%A in ("%CMAKE_VER%") do (
	set "CMAKE_MAJOR=%%A"
	set "CMAKE_MINOR=%%B"
)
if %CMAKE_MAJOR% GTR 4 exit /b 0
if %CMAKE_MAJOR% LSS 4 goto :cmake_too_old
if %CMAKE_MINOR% LSS 2 goto :cmake_too_old
exit /b 0

:cmake_too_old
echo Visual Studio 2026 projects need CMake 4.2 or newer. This cmake is %CMAKE_VER%.
exit /b 1
