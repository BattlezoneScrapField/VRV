# Stationed turret repair

The owner's current game loaded Strategy02 SHA256
`35E6E7514E1C665EBD86FFB09F4A545EA3497BB708ABBE6BAE9D9A5D4E77BA4E`,
matching the latest local package. Passive PDB-based reads found team 1 turret
197134167 retaining base Defend on-station job 6, native command NONE, health
14.0–14.2%, repair destination 0 and global repair threshold 25%. Friendly
service pods were present. This establishes retained Defend with missing
station repair; it does not establish failed input dispatch or acceptance of
any particular pod's terrain route.

`UpdateTurret` formerly initiated repair only for moving, undeployed turrets.
`PlaceBaseTurret` already repaired damaged turrets at initial acceptance, but
damage after arrival never took that path. Repair now covers every active
turret defense mode, including deployed posts. It keeps the station, waypoint,
anchor and accepted mode, switches station jobs back to their moving variant,
and clears deployment/firing state before issuing the repair trip. Recovery
uses the existing 90% threshold, missing-destination and timeout handling.

Repair initiation respects native order ownership, the team's repair threshold
and the existing destination safety filters. New manual orders still cancel
the job; repair Off disables it. Search attempts use the existing staggered
half-second validation cadence. Healthy turrets skip the ownership scan.
Repair handling precedes the transit dig-in rule, so shots during the trip
cannot overwrite the reserved return station. At departure from repair the
shot timestamp is refreshed; a genuinely new shot during ordinary transit
still uses the existing dig-in behavior.

`Test-Defense.ps1` passes 1431 checks in both Debug and Release. Added
cases cover all four turret defense modes at 10/20/30/60 TPS, damage after
stationing, aid appearing later, incoming fire during repair, partial healing,
return transit and renewed station duty, player Go To/Hold/Follow precedence,
repair Off, a consumed friendly pod and staggered destination polling. The
saved preimage fails 34 of the same final checks. Existing T-161 transit
dig-in cases remain enabled. `Test-CombatDraw.ps1` also passes 133419/133420
checks with byte-identical native geometry and no world enumeration.

Evidence is in `.temp/turret-defend-20261114`. Reads use only query/read process
access, exact DLL/PDB identities and validated release-vector ranges. Captures
are turn-stable but non-atomic. The first capture ending `1794609928.json` read
the vector header incorrectly and is invalid; `1794609955.json` and
`1794609987.json` supersede it. The game was not modified or restarted, and its
live log was not read. New-DLL physical gameplay is a separate verification.
