@echo off
setlocal
cd /d "%~dp0"
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64
ml64 /nologo /c /FoRing.obj legacy\Ring.asm || exit /b 1
if errorlevel 1 exit /b 1
set CC=cl /nologo /std:c++17 /W4 /WX /O2 /MT
%CC% /LD Mod.cpp /Fe:LMB1610CinematicFix.dll || exit /b 1
%CC% /DHUD /LD Mod.cpp Ring.obj /Fe:LMB1610Hud.dll || exit /b 1
if "%~1"=="" exit /b 0
%CC% Check.cpp /Fe:Check.exe || exit /b 1
%CC% /DHUD Check.cpp CheckPair.cpp Ring.obj /Fe:CheckHud.exe || exit /b 1
Check.exe "%~1\larp.exe" || exit /b 1
CheckHud.exe "%~1\larp.exe" || exit /b 1
%CC% LegacyCheck.cpp LegacyPair.cpp Ring.obj /Fe:LegacyCheck.exe || exit /b 1
LegacyCheck.exe "%~2\bin\larp.exe" "%~2\bin\larp-znver5.exe" "%~1\larp.exe" "%~1\larp_runtime.dll" "%~3" || exit /b 1
if /i not "%~4"=="replay" exit /b 0
%CC% /DHUD Replay.cpp Ring.obj /Fe:Replay.exe || exit /b 1
Replay.exe "%~2\logs\play.log" "%~1\logs\play.log" || exit /b 1
