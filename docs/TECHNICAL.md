# Compatibility tests for v1.4.0

The maintainer confirmed both DLLs working in game on LMB 0.9.1, Series S at 1920×1200 SDR. Both logs reported ACTIVE. LMB 0.8.1, Series X and 2560×1600 have offline coverage only for this release.

## Offline checks

All checks below passed on the local Windows x64 machine. The test builds used MSVC with warnings treated as errors. No game code ran.

- Host checks used the actual 0.8.1 standard and Zen 5 executable headers and 0.9.1 executable/runtime pair. Unknown and mismatched combinations were rejected. Both production DLLs loaded inertly in the test process.
- Both existing launch records were replayed in memory. They identified Series S at 1920x1200. Addresses from a different process were rejected.
- 0.8.1 tests used a read-only retail file mapping with private copy-on-write edits to simulate startup. The original writable cache image was not used or recreated. The tests substitute the mapping for the live title module. Both profiles, both sizes and both load orders were checked. A separate simulated Series X virtual HUD record verified delegation without installing a second HUD hook. Static Series X was a fallback test, not an observed native session.
- Static HUD tests checked both UI pool fields, original output size, page protections, mock controller calls, conflict handling, simulated write failures and rollback. Cinematic tests checked independent activation and repeated activation.
- 0.9.1 tests used private copies of executable sections, simulated boot controls and mock observers. Both orders passed on Series S and X at both resolutions. The checks compare all 35 boot descriptors against expected changes.
- Each implementation tested 5,604 vertical positions per load order across the four static/profile and resolution combinations. Virtual HUD delegation is excluded from that count. Other display modes and wrong title builds were rejected.

These checks cannot establish the actual frame appearance, native virtual HUD accuracy, stability or GPU performance. The 0.8.1 loader still needs live validation. Cross-PC testing is pending.

## Reproduce

Use Windows x64, Visual Studio 2022 Build Tools in its default location, the Windows SDK and MSVC including MASM. Work in an extracted source folder outside LMB. Build.cmd without arguments builds the two DLLs. For offline tests pass the 0.9.1 directory, 0.8.1 directory and original retail executable path, in that order. Append replay only if both existing logs contain supported static Series S sessions.

    Build.cmd "<LMB-0.9.1>" "<LMB-0.8.1>" "<retail-executable>" replay

The test executables and objects stay in the build folder. Do not install them.
