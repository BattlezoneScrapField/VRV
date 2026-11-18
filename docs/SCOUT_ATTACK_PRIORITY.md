# Scouts interrupting a manual Attack on Gun Spire, 2026-11-13

The owner reported that Space/3 Attack was accepted and lost a few seconds
later. The selected group showed Go To. Passive reading of the existing game
confirmed a VRV command loop against the pictured Gun Spire; this was not
inferred from the screenshot alone.

The observed game was PID 35248, with installed `strategy02.dll` SHA256
`00b72beca82209ef05b24b82c98b7d8d8ae1bb4d0199890d55b270974355fd0a`
(file timestamp 19:55:41 +02:00). An archived DLL with that exact hash and its
matching private PDB were available under
`.saipen/evidence/T-876/running-module-symbols`. DbgHelp supplied field offsets.
ReadProcessMemory used query/read rights only: no injection, pause, debugger,
native calls in the target, live log reads or game-state writes. These are
local diagnostic observations, not REA Evidence records.

In 75 snapshots over 15 seconds at 30 TPS, Scout handle 1093679264 repeatedly
switched between Attack (4) on target -1528811660 and Go To (3) with no target.
Selected transitions:

| Elapsed seconds | Turn | Native command | `m_HuntFlankUntil` |
| --- | --- | --- | --- |
| 0.00 | 19870 | Go To | 19916 |
| 1.61 | 19918 | Attack, same target | 0 |
| 2.62 | 19948 | Go To | 20006 |
| 4.64 | 20009 | Attack, same target | 0 |
| 5.66 | 20039 | Go To | 20096 |
| 7.67 | 20100 | Attack, same target | 0 |
| 8.69 | 20130 | Go To | 20186 |

`m_HuntDriven` and `m_HuntRepairSpot` were zero. A later native-object read
validated both full handles: the Scout was team 1 at full health; its target
was the team 6 **Gun Spire**, still alive at about 37% health. The native
resolver and object command/target fields (+0x440/+0x444) were checked against
function bytes read from that same live executable. Snapshots are not atomic;
the Orders turn counter was checked around the controller-array reads.

`UnitOrders::UpdateHunter` applied its lateral line-of-fire helper to **every
human-team Attack**, including direct player orders. A positive
`UnblockLineOfFire` result sent a Go To and delayed resuming Attack for two
seconds. One second after resumption, the same helper could intervene again.
This explains the observed repeated interruption. Which terrain or spacing
condition made the helper reject this particular lane is unverified; no such
assumption is needed to preserve a manual order.

The helper now runs only for a legacy autonomous Hunt leg whose saved target
matches the current Attack target. Direct player Attack stays with the native
attack process. A new explicit Attack target or other explicit command also
cancels a pending legacy flank before its old target can be restored. The
newer HuntTactics and UnitDefense controllers keep their existing independent
movement logic. No persistent fields, save formats or lockstep inputs change.

Evidence: `.temp/scout-attack-20261113` in the parent BZDECOMP workspace:
`loaded-dll.json`, `gun-spire.png`, `orders-35248-1794606569.json`,
`native-reads.json`, `native-targets.json`, source preimages and test logs.
`read-orders.py` and `read-native.py` are bounded one-session diagnostic
scripts; their captured process/module/engine addresses must be re-established
before reuse.

`tools/Test-ManualAttack.ps1` executes the production UpdateHunter body in
Debug and Release at 10/20/30/60 TPS. It checks that a permanently rejected
coarse lane cannot interrupt manual Attack, stale Hunt state cannot authorize
that interruption, owned Hunt still flanks and resumes, and a new Attack or
Hold cancels a pending flank. The old source fails the first manual-order
assertion. The fix has 24 passing checks per configuration. Hunt, Defense,
MPI rules and save compatibility checks also passed. Live behavior of the
fixed DLL remains unverified until a new game loads it.
