Tempo | ViceHook Xbox 1.0.2.1 | story mode
Place Tempo.asi beside RollClub.asi with the game closed.
Lock onto a convenience store or gas station clerk on foot within 4.5 m. Other shops do not sell Tempo. Free pills have a shared five-minute real-time cooldown across restarts. G buys one pill using story cash. $25 per pill, free if cash is $25 or less because the wallet requires a dollar left. No BuckMe debit. Wallet errors block purchase.
The purchase prompt is a separate overlay. Hold Tab for inventory, press H while the pill tile is visible to use. Five pills max, shared between characters. 35% speed for 45 foreground seconds with a plum and amber gradient under the pulsing crimson edges and experimental native slow-motion audio (mode 0). Inventory is stored separately from game saves. Back up saves before testing. The purchase goes through the game's own money setter, so the cash display drops at once.
Wallet.h adapts Fight Club's Kerosene wallet with a price guard. See LICENSE.port and LICENSES. Build with build.cmd and local ViceHook SDK.
A synthesized double heartbeat follows the red pulse, accelerating from 50 to 150 BPM over the last 15 seconds through the Windows default audio output. It mutes in map/pause and on focus loss.
Place Tempo.ini beside Tempo.asi. Under [Audio], set Heartbeat=0 to mute the heartbeat or SlowMotionAudio=0 to skip native slow-motion audio. Both default to 1. Settings reload with each pill.
Successful paid and free pickups show a native HUD toast via the embedded VISE Game UI port reading "+1 Tempo".
The pill tile appears when Quick Select is visible while holding Tab and hides immediately on release.
Press H while the tile is visible to queue one pill. Release Tab to activate. On foot, Tempo requests the native generic quick pill animation before the effect. The effect starts once playback finishes. Vehicle use, climbing, swimming, ragdoll and animation failures skip the gesture. Playback status is logged to ViceHook.log. A native type 4 tip describes the effect. Animation parameters adapted from VISE plugins/vise-menu/src/anim_player.hpp (MIT). Doses cannot stack. The effect clock stops while unfocused. Disable the old Adrenaline.asi before loading Tempo. On first launch Tempo imports Adrenaline.asi.txt if present. VISE toast code adapted from https://github.com/letilav0/VISE/blob/main/core/src/game_ui.cpp (MIT).



