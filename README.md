# Tempo for GTA VI

Tempo adds a slow-motion pill to the Quick Select wheel in story mode. One dose slows game time to 35% for 45 seconds. The heartbeat and red pulse hold at 50 BPM for 30 seconds, then build to 150 BPM over the final 15 seconds.

## Install

1. Back up your story save. Tempo can spend in-game cash and tracks its pills separately from your save.
2. Close the game and download **Tempo-v1.0.1-win64.zip** from [Releases](https://github.com/KingofKFCJamal/Tempo-GTA6/releases/latest).
3. Install ViceHook for Xbox build 1.0.2.1. Put Tempo.asi and Tempo.ini in its mods folder. Keep your existing INI when updating.
4. Remove the old Adrenaline.asi if installed. Keep Adrenaline.asi.txt in the mods folder for the first launch so Tempo can import your inventory.

## Controls

| Input | Action |
| --- | --- |
| Focus a convenience store or gas station clerk and press G | Buy one pill within 4.5 m. Carry up to five. Other shops do not sell Tempo. |
| Hold Tab and press H | Queue one dose while the pill tile is visible. |
| Release Tab | Take the pill. The 45-second effect starts when the animation finishes. Doses cannot stack. |

A pill costs $25. If you have $25 or less, you can claim one free pill every five real minutes. This leaves at least $1 in the wallet on paid purchases. No BuckMe charges. Characters share the inventory and cooldown in Tempo.asi.txt.

## Sound

In Tempo.ini under [Audio], set Heartbeat=0 or SlowMotionAudio=0 to disable either effect. Both default to 1. Changes apply on the next dose.

## Compatibility

Use in story mode. Avoid combining Tempo with other time-scale mods. The game supplies the quick pill animation and displays a HUD tip when the effect begins. If the clip cannot load, the effect still activates. Check ViceHook.log for playback diagnostics.

## Build and credits

Run build.cmd with Visual Studio 2026 Community and the ViceHook SDK. Set VICEHOOK_INC to your SDK include directory if it differs from the default. The build produces Tempo.asi.

Clerks.inc lists the convenience store and gas station clerks by character hash, the key the game gives each persistent character, and ClerkModels.inc the ped models named for those shops. Tempo asks a focused ped for its character hash first, so a clerk is matched by who they are rather than by a model shared with every other shop.

See LICENSE, LICENSE.port and LICENSES for licensing and attribution. The wallet derives from Fight Club and Kerosene. Native notifications and animation parameters adapt [VISE](https://github.com/letilav0/VISE). No game animation assets are bundled.

## Image Dump

<img width="810" height="467" alt="CapCut_32JGffZh93" src="https://github.com/user-attachments/assets/07d91cec-444d-4243-9c8f-deeb43b0f02a" />
<img width="164" height="88" alt="CapCut_dys7nT2mFJ" src="https://github.com/user-attachments/assets/bdd0ba0e-f0cd-4f8a-8598-c1e5674cb014" />
<img width="2560" height="1440" alt="vodka_IUgGWuX4nG" src="https://github.com/user-attachments/assets/264d62b5-8a89-4687-8990-eae3dee9205f" />
<img width="810" height="466" alt="CapCut_NfRBJLQp8W" src="https://github.com/user-attachments/assets/83826778-1eeb-4390-a03c-ffaaaffcc719" />
