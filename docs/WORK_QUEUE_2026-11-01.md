# VRV — owner request 2026-11-01, SRC-497 / T-566

Execution order is provisional, from the cheapest confirmed repair to the
larger integrations. Engine pilot work stays last, as requested. These are
separate acceptance items; an existing implementation is not a gameplay PASS.

| Order | Ticket | Requested outcome | Initial state |
| --- | --- | --- | --- |
| 1 | T-567 | Audit every HUD/menu theme: readable map/race lists, selected/hover/disabled states, visible Shift-linked weapon indication, including custom colours. Screenshot `M:\__REC_M\Screenshot 2026-11-01 00-33-31.png`. | Working: selected list text is forced white while its background becomes near-white. |
| 2 | T-540 (existing) | ISDF HL2-style guided rocket, Shadow-like effects/damage, no lock, much faster travel, shorter fire cooldown, next available Armory Rockets slot, surface dot only during active fire/guidance. | Existing source has 160 m/s, 0.65 s, Rockets slot 5; reconcile actual production adapter and assets, gameplay still pending. |
| 3 | T-568 | Rework all Ctrl+. pages and subpanels: larger useful area, dense readable layout, fewer blank regions, more useful controls, grouping, descriptions of what each setting does and scoped defaults. | Queued; preserve keyboard/click agreement and supported HUD scales. |
| 4 | T-573, linked T-562/T-536 | Satellite View must implement every advertised Ctrl+. option: profiles, WASD/edges, drag, zoom, recenter, grid, selection/orders, queues/markers and exit behaviour. | Queued; previous key-4/native-Logout repair is installed, physical-key acceptance pending. |
| 5 | T-569 | Automatically orient player-planned buildings toward the player: Service Bay opening, Factory exit, with correct faction/model frontage offsets. | Queued; preview and final building must agree, respect deliberate manual rotation. |
| 6 | T-570 | Cockpit radar: saved grid-density control, airborne player-to-ground line, independently chosen custom radar colour. | Queued; follow actual cockpitradar renderer, preserve ground/air and style/scale behaviour. |
| 7 | T-571 | Camera Pod third ability: cycle players and follow their full first-person view. | Queued; no control theft, handle death/respawn/disconnect, respect multiplayer observer permissions. |
| 8 | T-572 | MPI/PVP Start: deeply inventory every VRV addition against VSR; host toggles for all eligible features, Save/reset, up to 3 local presets. Jet, Shield, smarter AI and cosmetic policy included. | Queued; distinguish synchronized gameplay, host presentation policy, local preferences and required infrastructure. Do not promise bit-identical VSR without evidence. |
| 9 | T-574, linked T-539/T-492 | BZ1-style snipe-hop: retain outgoing aimed world point, yaw/pitch and camera parallax through ship exit. | Final engine queue. Existing production raycast compensation needs revalidation, especially actual firing alignment. |
| 10 | T-541 (existing) | Responsive pilot mouse/camera/movement feel comparable to a modern FPS; investigate the native pipeline and fixed-rate smoothing/turn limits, add controls only where safe. | Last. Measure latency, turn rate, frame-rate independence and firing alignment; do not equate camera-only turning with correct aim. |

Shared requirements: preserve existing dirty work, save/load and MPI authority;
use actual production paths in tests, retain native AL-return ABI guards, keep
real gameplay acceptance separate from fixtures, preserve rollback copies and
the single-prior-generation package policy. No desktop input automation.
