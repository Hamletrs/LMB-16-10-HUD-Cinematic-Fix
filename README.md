# 16:10 HUD & Cinematic Fix

### For Larp More Better (LMB)

**v1.3.0 · LMB 0.9.1 · Series S and Series X · 1920×1200 and 2560×1600 SDR · Windows x64**

[**Download v1.3.0 for Windows x64**](https://github.com/Hamletrs/LMB-16-10-HUD-Cinematic-Fix/releases/download/v1.3.0/LMB-1610-Cinematic-HUD-Fix-v1.3.0-win64.zip) · [SHA-256](https://github.com/Hamletrs/LMB-16-10-HUD-Cinematic-Fix/releases/download/v1.3.0/LMB-1610-Cinematic-HUD-Fix-v1.3.0-win64.zip.sha256) · [Installation](#install) · [Compatibility](#compatibility) · [Technical notes](docs/TECHNICAL.md)

Two independent native DLLs for 16:10 displays. Install both or choose just the fix you need.

| Module | What changes |
| --- | --- |
| **Cinematic Fix** | Removes the broken black bars in cutscenes. Subtitles remain visible in the example below. |
| **HUD Fix** | Gives the minimap, status bars, prompts, pause map and menus the full display height. Aligns the controller reticle with the selected map destination. |

**Using LMB 0.8.1?** Download [v1.1.1](https://github.com/Hamletrs/LMB-16-10-HUD-Cinematic-Fix/releases/tag/v1.1.1). For the previous LMB 0.9.1 package, see [v1.2.0](https://github.com/Hamletrs/LMB-16-10-HUD-Cinematic-Fix/releases/tag/v1.2.0).

## Before and after

These screenshots illustrate the original fixes on LMB 0.8.1.

The map reticle moves up by 60 pixels at 1920×1200 and 80 pixels at 2560×1600. The game still handles input and waypoint selection.

A centered 1920×1080 interface leaves **60 pixels above and 60 below** on a 1920×1200 display. HUD Fix uses the full height while preserving the game's own margins. Select any screenshot to open it at full size.

### Pause map

| Before | After |
| :---: | :---: |
| [![Gameplay visible above and below the centered pause map](docs/images/map-before.png)](docs/images/map-before.png) | [![Map reaches the top and bottom of the display](docs/images/map-after.png)](docs/images/map-after.png) |

Look above the navigation tabs and below the map. Both strips of gameplay disappear.

### Open-world HUD

| Before | After |
| :---: | :---: |
| [![Status bars sit low and the minimap floats above the bottom edge](docs/images/hud-before.png)](docs/images/hud-before.png) | [![Status bars move up and the minimap sits closer to the bottom edge](docs/images/hud-after.png)](docs/images/hud-after.png) |

Compare the status bars at the top left, the account balances at the top right and the minimap at the bottom left. The camera angles differ between captures.

### Pause menu

| Before | After |
| :---: | :---: |
| [![Save menu title and controls inset from both edges](docs/images/menu-before.png)](docs/images/menu-before.png) | [![Menu fills the available height with controls near the bottom](docs/images/menu-after.png)](docs/images/menu-after.png) |

The title moves up and the version number and button prompts move down.

### Cutscenes

| Before | After |
| :---: | :---: |
| [![Thin strips of the airport scene show through the black bars](docs/images/before.png)](docs/images/before.png) | [![Airport cutscene fills the screen with subtitle visible](docs/images/after.png)](docs/images/after.png) |

Cinematic Fix removes the bars entirely. The two captures show separate playthroughs of the same shot.

## Install

1. Close the game and launcher. Extract the **win64 ZIP** outside the game folder.
2. Copy the contents of the ZIP's `mods` folder into the `mods` folder next to `larp.exe`. For just one fix, copy its DLL and matching empty `.enable` file.
3. Start LMB with native mods enabled. Check each installed DLL in the **Mods** tab and look for `ACTIVE` in its latest log entry.

**Upgrading from an earlier fix** · Replace both older DLLs if you use both fixes. Keep the matching enable files. Remove any standalone map ring plugin. No cache rebuild is needed.

![Both native DLLs enabled in the LMB Mods tab](docs/images/mods-enabled.png)

```text
LMB/
├── larp.exe
└── mods/
    ├── LMB1610CinematicFix.dll
    ├── LMB1610CinematicFix.dll.enable
    ├── LMB1610Hud.dll
    └── LMB1610Hud.dll.enable
```

### Logs and removal

Each module creates its own `.dll.log` alongside the DLL. `ACTIVE` means the change was applied. `PROBE` means diagnostics only. `SKIP` explains why the module did nothing. A missing log leaves activation unconfirmed.

Close the game before making changes. Remove one module's `.enable` file to leave it in diagnostic mode. Remove its DLL, enable file and log to uninstall it. The other module works independently.

## Compatibility

Both DLLs passed offline tests with Series S and Series X at 1920×1200 and 2560×1600. Live validation of v1.3.0 on those configurations is pending. The previous v1.2.0 was confirmed in game on Series S at 1920×1200. No particular GPU brand is required by the mod.

LMB must report a supported native SDR mode. A 16:10 monitor alone is insufficient. Some launcher settings can select a 16:9 fallback, especially on Series S. LMB 0.9.1 does not expose 1280×800 through this native display path. The modules leave the output, render resolution, FOV and caches unchanged. Avoid overlapping HUD overrides, VI-Ultrawide and DXGI proxies.

**Reported visual issue** · Occasional ghosting or flashes while scrolling the in-game phone. The cause is unknown. To compare, restart with both modules disabled, then try each separately with the same settings.

[Technical notes and tests](docs/TECHNICAL.md) · [Changelog](CHANGELOG.md) · [Credits](CREDITS.md) · [GPL-3.0-or-later](LICENSE)

Author and maintainer: [Hamletrs](https://github.com/Hamletrs).

> This is an independent, unofficial community modification for Larp More Better (LMB). All trademarks and game content belong to their respective owners. No original game files are distributed.
