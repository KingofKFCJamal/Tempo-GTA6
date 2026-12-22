@echo off
setlocal
cd /d "%~dp0"
if not defined VICEHOOK_INC set "VICEHOOK_INC=%LOCALAPPDATA%\AmericasLauncher\sources\vicehook\sdk\inc"
if not exist "%VICEHOOK_INC%\natives.h" (echo Set VICEHOOK_INC to the ViceHook SDK include folder. & exit /b 1)
call "C:\Program Files\Microsoft Visual Studio\18\Community\Common7\Tools\VsDevCmd.bat" -arch=x64 || exit /b 1
lib /nologo /def:ViceHook.def /machine:x64 /out:ViceHook.lib || exit /b 1
cl /nologo /std:c++17 /O2 /MT /EHsc /LD /I"%VICEHOOK_INC%" Tempo.cpp ViceHook.lib user32.lib /link /OUT:Tempo.asi
