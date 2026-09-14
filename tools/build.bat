@echo off
rem ============================================================
rem  Revision11 build helper (Windows, MSBuild).
rem  Usage:  tools\build.bat            -> Release x64
rem          tools\build.bat Debug x86  -> Debug Win32
rem  Arguments: <Configuration> <Platform>
rem  Defaults:  Release x64
rem ============================================================
setlocal EnableDelayedExpansion

set CFG=Release
set PLAT=x64
if not "%~1"=="" set CFG=%~1
if not "%~2"=="" set PLAT=%~2

set MSBUILD="C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe"
if not exist %MSBUILD% set MSBUILD=msbuild

set SLN=%~dp0..\platform\windows\Revision11.sln

echo == Revision11 build: %CFG% ^| %PLAT% ==
%MSBUILD% %SLN% /m /nologo /p:Configuration=%CFG% /p:Platform=%PLAT%
set RC=%ERRORLEVEL%
if not %RC%==0
(
    echo == Build FAILED with code %RC% == exit /b %RC%
)

echo == Build succeeded ==
if /I "%PLAT%"=="x64"
(
    set OUT=%~dp0..\platform\windows\x64\%CFG%
)
else
(
    set OUT=%~dp0..\platform\windows\%CFG%
)
echo Output: %OUT%\Revision11.exe
exit /b 0
