# Changelog

## v1.4.0 — Universal

- Detect supported LMB 0.8.1 and 0.9.1 builds independently in each of the same two DLLs.
- Support native 1920x1200 and 2560x1600 SDR sessions on recognized Series S and Series X paths.
- Respect the Series X virtual HUD on 0.8.1. Check for a conflicting standalone map plugin.
- Restore the static UI layout if reticle installation fails cleanly.
- Include version, profile and native mode in the startup log.

## v1.3.0 — Series X and 2560×1600 support

- Recognize native Series S and X sessions at 1920×1200 and 2560×1600.
- Derive UI allocation and reticle correction from the verified output.
- Report profile, native output and activation status. Handle longer module paths and launch logs.
- Forget stale map bindings when the cursor or handler is invalid. Test both module load orders.
- Add offline coverage for both profiles and reject unsupported outputs including 1280×800.

## v1.2.0 — LMB 0.9.1

- Adapt both native DLLs to the 0.9.1 loader and its runtime display controls.
- Preserve the full-height HUD, controller map alignment and cinematic bar removal at 1920×1200 SDR on Series S.
- Keep the map correction inside HUD Fix. Each module can be enabled separately.
- Record a report of ghosting while scrolling the in-game phone. The cause remains unconfirmed.

## v1.1.1 — Controller map selection

- Align the pause-map reticle with the selected destination on the 1920×1200 Series S layout.
- Include the correction in HUD Fix. Cinematic Fix remains independent and unchanged.
- Log reticle activation separately within the HUD log and skip conflicting map hooks.

## v1.1.0 — Cinematic & HUD Fix

- First stable bundle with two independently selectable native modules.
- Restore the full 1920×1200 interface on the Series S profile. The pause map now reaches both screen edges, and the HUD uses the extra 60 pixels at each end.
- Keep the cinematic bar removal logic and add separate activation logs and tests for HUD Fix.
- Include before-and-after captures for gameplay, menus, the pause map and cutscenes.

## v1.0.0 — Pre-release

- Initial Windows x64 DLL for native deferred loading on LMB 0.8.1.
- Restrict the height change to confirmed 1920×1200 native SDR sessions.
- Check host identifiers, title identity, module mapping and instruction context before activation.
- Provide opt-in activation, diagnostic logging and an isolated compatibility harness.
- Confirm startup on an RTX 4060 Laptop GPU.
