# LMB 0.9.1 technical notes

Both DLLs use the same startup checks in Mod.cpp. The native loader runs them before the title starts. They require the recognized executable and runtime, the current launch log on redirected stdout, Series S and native 1920×1200 SDR. An empty DLL-specific .enable file opts into changes for that process. Check the last line of each .dll.log after launch.

## Runtime changes

- Cinematic Fix switches the existing letterbox control off for cinematics by setting the removal flag. It does not install a graphics proxy.
- HUD Fix checks the stock UI dimensions and the two map observer slots. It increases the Series S UI pool from 84 to 90 MiB and sets the UI plane to 3840×2400. Output dimensions and temporal scale stay unchanged.
- The HUD module chains the original observers. For the recognized map cursor Y binding it subtracts 120 UI units (60 display pixels) from the displayed ring position. The selection coordinates remain intact.
- Both modules change process memory only. Close LMB before replacing, disabling or removing either DLL. Other builds may skip activation.

## Build and check

Use Windows x64 with Visual Studio 2022 Build Tools, MSVC and a Windows SDK. The script assumes the default Build Tools path. Run from the source directory after a normal supported launch has produced logs/play.log.

~~~bat
Build.cmd "D:\LarpMoreBetter-0.9.1"
~~~

The script builds both DLLs and two test programs. Check.cpp reads the first 70 lines of the existing log and maps larp.exe without executing it. It copies relevant sections to private memory, simulates boot parameters and uses mock map observers. Tests cover resolution rejection, probe mode, activation, repeat activation and 1,201 vertical positions. The log check expects the recorded base to differ from the test process. These checks do not exercise GPU rendering.

The maintainer confirmed both modules active in a live session and reported that the fixes work. Phone scrolling artifacts have no confirmed cause. No independent frame-time or image-quality benchmark was performed.

The legacy081 directory preserves the previous implementation. See the v1.1.1 tag for its original build tree and release files.
