@echo off
setlocal EnableExtensions
set "QMAKE=%~1"
if "%QMAKE%"=="" set "QMAKE=%VMP312_QT_QMAKE%"
if "%QMAKE%"=="" if defined QTDIR set "QMAKE=%QTDIR%\bin\qmake.exe"
if "%QMAKE%"=="" (
  echo usage: build_qt_gui.cmd ^<path-to-qmake.exe^> ^[build-dir^]
  exit /b 2
)
if not exist "%QMAKE%" (
  echo qmake not found: "%QMAKE%"
  exit /b 3
)
set "BUILD_DIR=%~2"
if "%BUILD_DIR%"=="" set "BUILD_DIR=%VMP312_QT_BUILD%"
if "%BUILD_DIR%"=="" set "BUILD_DIR=%TEMP%\vmp312_qt_build"
where nmake >nul 2>nul
if not errorlevel 1 goto have_nmake
set "VSPATH="
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist "%VSWHERE%" for /f "usebackq tokens=*" %%I in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSPATH=%%I"
if not defined VSPATH if defined VSINSTALLDIR set "VSPATH=%VSINSTALLDIR%"
if defined VSPATH if exist "%VSPATH%\VC\Auxiliary\Build\vcvars64.bat" call "%VSPATH%\VC\Auxiliary\Build\vcvars64.bat" >nul
where nmake >nul 2>nul
if errorlevel 1 (
  echo nmake not found: run from a Visual Studio x64 developer prompt
  exit /b 4
)
:have_nmake
for %%I in ("%QMAKE%") do set "QTBIN=%%~dpI"
set "PATH=%QTBIN%;%PATH%"
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"
pushd "%BUILD_DIR%"
"%QMAKE%" "%~dp0Vmp312Gui.pro" CONFIG+=release
if errorlevel 1 (
  popd
  exit /b 10
)
nmake /NOLOGO
set "RC=%ERRORLEVEL%"
popd
exit /b %RC%
