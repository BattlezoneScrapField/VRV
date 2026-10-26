# Default Public Version 2.0.185 port

Target: Steam **Default Public Version**, executable version 2.0.185
(PE timestamp `5cd3ca32`, image size `0a997000`, Steam build 3807009).
The separate `community` and `communitypatch` beta branches are not this target.
The 2.0.200/206 targets are superseded for this port.

Acceptance requires preserving the existing VRV behavior. Missing SDK calls
must receive working replacements; skipping a feature or returning a constant
is not a completed port. Existing unrelated working-tree changes are retained.

## Coverage

| Surface | Required behavior | Status |
| --- | --- | --- |
| Five mission DLLs | Load and run on the public executable without missing imports | Open |
| Damage callback | Shields, spawn protection, player friendly-fire policy, each world | Open |
| Bullet notification | Firing ends spawn protection | Open |
| UI state queries | Native and VRV command rows, Esc pages, HUD visibility | Open |
| Vehicle controls | Actual current-world axes and buttons, including Special | Open |
| Native jet | Independent input, network history, prediction, cooldown and effects | Open |
| Native hover | Per-instance lift, prediction and save/load | Open |
| Native wrecks | One wreck, normal other death effects, prediction | Open |
| Betty | Separate text and audio switches, preserve ordinary audio | Open |
| Group capacity | Build into a compatible visible group with room | Open |
| Terrain bounds | Actual map bounds for tactics and safe orders | Open |
| AI paths | Create and update the paths used by the CPU director | Open |
| Visibility/objectives | Team-specific radar and targeting behavior | Open |
| Deployment/animation | Preserve AI transitions and deploy animation direction | Open |
| Explosion/audio | Shield/jet visuals and distant explosion sound | Open |
| Save/load and network | Preserve saved layouts and deterministic world decisions | Open |
| Package/install | One current `dist/workshop/VRV` and `dist/VRV.zip` | Open |
| Maps, especially vac34 | Preserve all ten owned layouts and IA/MPI entries; load every map on 185 | 190/190 catalogue engine loads; ten owned maps restore exactly |
| First-load preparation | Prepare newer installed maps before the native object reader, without player setup | Native startup and four subsequent first-map loads PASS; empty profile reaches native pilot login |

## Verification boundaries

An import-table check establishes loader compatibility only. Synthetic native
fixtures establish ABI and preservation properties only. Actual engine startup,
mission runs, input, save/load, and multiplayer need their own recorded evidence.
Never describe an untested surface as having reached gameplay parity.

Local engine captures and analysis remain outside the public source tree.

## Current evidence

All five mission DLLs build with the installed public SDK, and the complete
import inspection reports no missing engine imports. Native trampoline fixtures
pass for commands (58 debug and release), Betty (140 in both configurations),
physics/input/prediction (65,692), wreck ownership (113), and damage/bullet event
adapters (26 debug and release). These are component verdicts.

The gameplay suite reached its save-shape check and exposed the test's dependence
on the newer SDK. After including the public compatibility declarations the same
50 saved records retain their expected sizes. Remaining checks still need a final
complete run after the port is finished.

The original failure at byte 411 is now reproduced and corrected by the
reviewed record converter. All ten owned binary maps load and restore exactly.
The catalogue campaign reached MISSION for 190/190 entries, including retries;
this is a map-load verdict, not a gameplay verdict for every mission DLL.

VRV's startup mission now prepares an isolated native overlay before the player
can load a map. All three newer dependency maps (`admemvolcvsr`, `STBolt`,
`vsrterrace2`) load first in that same process after conversion. The native
converter's output matches the Python converter byte for byte. `vsrIX7Forts`
also loads after missing embedded-name and terrain companions receive local
aliases with unchanged source bytes. Subscribed originals remain untouched.

The startup module is `VrvPrepare.dll`, in addition to the five gameplay DLLs.
Its empty mission returns to the native menu without an abort confirmation.
Version 0.3.19 adds native command-history transport for tactical input, team
automation and shared live settings. The carrier and application adapters have
component fixtures; paired gameplay and late join still require engine verdicts.
