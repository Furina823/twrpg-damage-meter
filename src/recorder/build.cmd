@echo off
rem Builds TWRPGBossDamage.mix from recorder.cpp. Needs Visual Studio or the free "Build Tools for Visual Studio" with "Desktop development with C++".
rem build.cmd        the release build, the same as on the release page (same compiler version: same file, see docs\HOW-IT-WORKS.md)
rem build.cmd debug  a build that also writes a debug log beside its data
setlocal
cd /d "%~dp0"
set VSWHERE="%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist %VSWHERE% echo Visual Studio's C++ tools were not found. & exit /b 1
for /f "usebackq delims=" %%i in (`%VSWHERE% -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set VS=%%i
if not defined VS echo Visual Studio's C++ tools were not found. & exit /b 1
call "%VS%\VC\Auxiliary\Build\vcvarsall.bat" x64_x86 >nul || exit /b 1
if not exist build mkdir build
rem /pathmap: the compiler mixes the name of the folder into its result. With this every folder gives the same file.
set D=
set O=TWRPGBossDamage
if "%1"=="debug" set D=/DDEBUGLOG& set O=TWRPGBossDamage_debug
cl /nologo /utf-8 /O2 /MT /W3 /wd4996 /wd4244 /wd4267 /wd4731 /wd4838 /wd4309 /LD /GS- /EHs-c- /std:c++17 /Brepro /experimental:deterministic "/pathmap:%~dp0=E:\TWRPG Mods\TWRPGBossDamage\src\\" %D% recorder.cpp /Fo:build\r.obj /Fe:build\r.dll /link /DYNAMICBASE /NXCOMPAT /OPT:REF /Brepro user32.lib || exit /b 1
copy /y build\r.dll build\%O%.mix >nul
certutil -hashfile build\%O%.mix SHA256
