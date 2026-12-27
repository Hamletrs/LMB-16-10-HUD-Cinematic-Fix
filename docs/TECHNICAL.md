# v1.3.0 compatibility and testing

Both DLLs target the recognized LMB 0.9.1 Windows x64 native executable and runtime. They validate the launch log against the mapped title and native display cells. Conflicting settings, unknown builds and unsupported display modes are skipped. Each module uses a matching .dll.enable file. Install only the modules you need.

| Native SDR output | Profiles | UI memory before / after | Map ring shift up | Offline checks |
| --- | --- | --- | --- | --- |
| 1920×1200 | S and X | 84 / 90 MiB | 60 px | Pass |
| 2560×1600 | S and X | 98 / 104 MiB | 80 px | Pass |
| 1280×800 | S and X | unchanged | none | Rejected |
| 16:9 | S and X | unchanged | none | Rejected |

The S and X profiles use different UI pool slots. HUD Fix checks both and adjusts only the active one. Pool sizes include two surfaces per plane, tiled at 128×128 and rounded to 2 MiB. The HUD plane uses a width of 3840 and a height proportional to the output. Only the recognized map Y float binding receives a temporary value shifted by half the extra height (120 UI units). The original input and selection data stay unchanged. Cinematic Fix uses the native bar-removal flag independently.

See the [LMB display list](https://github.com/larp-more-better/larp-more-better/blob/v0.9.1/apps/larp/src/native/run.rs#L225-L230), [launcher fallback](https://github.com/larp-more-better/larp-more-better/blob/v0.9.1/launcher/apps/larp-launcher/src/frontier.rs#L453-L499) and [pool calculation](https://github.com/larp-more-better/larp-more-better/blob/v0.9.1/apps/larp/src/native/hooks.rs#L136-L168).

## Build and test

Run Build.cmd with the path to an LMB 0.9.1 folder as its only argument. Use Windows x64 and the default Visual Studio 2022 Build Tools installation with MSVC and a Windows SDK. Build outputs stay in the source directory.

Check.cpp maps larp.exe for reading without execution and copies the relevant sections into private memory. It uses synthetic launch records, simulated boot cells and mock observers. Each accepted combination checks probe mode, conflict handling, activation and a second activation attempt. The two modules run against the same private copy in both orders. The tests compare all 35 boot descriptors against the expected changes and check 5,604 vertical coordinates per order. They also check stale map bindings and rejection of every other resolution listed by the LMB 0.9.1 launcher. No GPU frames are rendered.

## Live validation checklist

On a separate test setup, verify the latest log lines for both modules. ACTIVE means the change was applied. PROBE indicates diagnostics only. SKIP gives the reason for inactivity. An unknown output means no native mode was confirmed. A missing log can indicate a disabled module, missing runtime or a folder without write access.

Check a cutscene, the minimap and prompts, pause menu edges and controller selection at several zoom levels. Compare both DLLs together and separately. Record LMB version, actual console profile, native resolution, GPU and the module status lines. Omit private paths and personal information.
