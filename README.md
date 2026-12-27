# LMB 16:10 HUD & Cinematic Fix

**Larp More Better 0.8.1 and 0.9.1 · Windows x64 · v1.4.0 Universal**

Remove broken black bars in cutscenes, use the full height of your 16:10 display and line up the controller reticle with the destination you select on the pause map.

[**Download v1.4.0 for Windows x64**][zip] · [SHA-256][checksum] · [Release notes][release] · [Install](#install) · [Before and after](#before-and-after)

[zip]: https://github.com/Hamletrs/LMB-16-10-HUD-Cinematic-Fix/releases/download/v1.4.0/LMB-1610-Universal-v1.4.0-win64.zip
[checksum]: https://github.com/Hamletrs/LMB-16-10-HUD-Cinematic-Fix/releases/download/v1.4.0/LMB-1610-Universal-v1.4.0-win64.zip.sha256
[release]: https://github.com/Hamletrs/LMB-16-10-HUD-Cinematic-Fix/releases/tag/v1.4.0

## Compatibility

**One download for both versions.** Each DLL detects the LMB build at startup. Install the same files on either version. No version switch or third map plugin is required.

| LMB | Profile | Native SDR output | HUD and controller reticle |
| --- | --- | --- | --- |
| 0.8.1 | Series S | 1920×1200 or 2560×1600 | HUD Fix adjusts the static interface and map ring. |
| 0.8.1 | Series X | 1920×1200 or 2560×1600 | When the native virtual HUD is detected, LMB handles the HUD and map. The static fallback requires a matching layout. |
| 0.9.1 | Series S or X | 1920×1200 or 2560×1600 | HUD Fix uses the native display controls and map observers. |

Cinematic Fix works independently on both versions. Where HUD Fix controls the reticle, it moves the visible ring up by 60 pixels at 1920×1200 or 80 pixels at 2560×1600. The game handles waypoint selection.

If LMB selects a 16:9 fallback, both fixes stay inactive. The native 16:10 path excludes 1280×800.

**Validation** · The maintainer confirmed both DLLs working in game on LMB 0.9.1, Series S at 1920×1200 SDR. Both logs reported ACTIVE. LMB 0.8.1, Series X and 2560×1600 have offline coverage only for this release. [Test details](docs/TECHNICAL.md).

## Choose your modules

Install either native DLL on its own or use both together.

| Module | What it does |
| --- | --- |
| **Cinematic Fix** · `LMB1610CinematicFix.dll` | Removes the cutscene bars that leave narrow strips of the image visible above and below the scene. |
| **HUD Fix** · `LMB1610Hud.dll` | Places the minimap, status bars and prompts near the screen edges. Expands the pause map and menus, and aligns the controller reticle without changing waypoint coordinates. |

HUD Fix calculates the UI memory it needs for the active profile and resolution. Neither module changes the output resolution, internal render resolution, field of view, graphics settings or caches. Avoid overlapping HUD overrides, VI-Ultrawide and DXGI proxies.

**Previous packages** · [v1.1.1 for LMB 0.8.1](https://github.com/Hamletrs/LMB-16-10-HUD-Cinematic-Fix/releases/tag/v1.1.1) · [v1.3.0 for LMB 0.9.1](https://github.com/Hamletrs/LMB-16-10-HUD-Cinematic-Fix/releases/tag/v1.3.0)

## Install

1. Close the game and launcher. Extract the **win64 ZIP** outside the game folder.
2. Copy the contents of the ZIP's `mods` folder into the `mods` folder beside `larp-launcher.exe` on 0.8.1 or `larp.exe` on 0.9.1. For just one fix, copy its DLL and matching empty `.enable` file.
3. Start LMB with native mods enabled. Check each installed DLL in the **Mods** tab and check the latest [log status](#logs-and-removal).

**Upgrading from an earlier fix** · Replace both older DLLs if you use both fixes. Keep the matching enable files. Move the older standalone `LMB1610MapRing.dll` and its matching enable file outside the mods folder. No cache rebuild is needed.

![Both native DLLs enabled in the LMB Mods tab](docs/images/mods-enabled.png)

```text
LMB/
├── larp-launcher.exe (0.8.1) or larp.exe (0.9.1)
└── mods/
    ├── LMB1610CinematicFix.dll
    ├── LMB1610CinematicFix.dll.enable
    ├── LMB1610Hud.dll
    └── LMB1610Hud.dll.enable
```

## Logs and removal

After starting LMB, open the latest entry in each module's `.dll.log` beside its DLL. Version 1.4.0 reports the detected LMB version, profile, native output and activation status. It also accepts longer module paths and launch logs.

| Status | What to check |
| --- | --- |
| `ACTIVE` | The module applied its fix. Check that the profile and resolution match your session. |
| `PROBE` | Diagnostics only. Restore the matching empty `.dll.enable` file to activate the fix. |
| `SKIP` | Read the reason on the same line. Check the LMB build, actual resolution and conflicting mods. |
| `NATIVE` | LMB 0.8.1 owns the Series X virtual HUD. The plugin avoids a second adjustment. |
| `ERROR` | Close the game and disable the affected module before restarting. |
| No new entry | Confirm native mods are enabled and the mods folder is writable. |

Close LMB before changing files. Remove one module's `.enable` file for diagnostics only. To uninstall it, remove its DLL, enable file and log. The other module can stay installed.

**Reported visual issue** · Occasional ghosting or flashes while scrolling the in-game phone. The cause is unknown. To compare, restart with both modules disabled, then try each separately with the same settings.

## Before and after

These screenshots illustrate the original fixes on LMB 0.8.1.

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

[Technical notes and tests](docs/TECHNICAL.md) · [Changelog](CHANGELOG.md) · [Credits](CREDITS.md) · [GPL-3.0-or-later](LICENSE)

Author and maintainer · [Hamletrs](https://github.com/Hamletrs).

> This is an independent, unofficial community modification for Larp More Better (LMB). All trademarks and game content belong to their respective owners. No original game files are distributed.
