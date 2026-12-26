@echo off
cd /d "%~dp0"
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64
set CC=cl /nologo /std:c++17 /W4 /WX /O2 /MT
%CC% /LD Mod.cpp /Fe:LMB1610CinematicFix.dll || exit /b 1
%CC% /DHUD /LD Mod.cpp /Fe:LMB1610Hud.dll || exit /b 1
%CC% Check.cpp /Fe:Check.exe || exit /b 1
%CC% /DHUD Check.cpp /Fe:CheckHud.exe || exit /b 1
Check.exe "%~1\larp.exe" "%~1\logs\play.log" || exit /b 1
CheckHud.exe "%~1\larp.exe" "%~1\logs\play.log" || exit /b 1
