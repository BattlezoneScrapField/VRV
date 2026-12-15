# Bug-fix list for the BZ2 1.3.7.2 DLL source and VSR

Prepared for General BlackDragon: fourteen issues in the public 1.3.7.2 DLL source that VSR builds
on, seven in the VSR mod. Everything below can be checked against the
public `BZ2 1.3.7.2-b132L Dll Source Code` package, the export tables of the
shipped DLLs, the shipped documents, or a BZCC game log. Line numbers refer to
the public 1.3.7.2 source. Every item has a suggested fix; the fixes are
already applied and tested in the open VRV build, so working code can be shared
on request.

Severity: **High** = crash, memory corruption or a feature that cannot work;
**Medium** = wrong gameplay behavior; **Low** = cosmetic or documentation.

## A. Public 1.3.7.2 DLL source (shared by Strategy02, Instant, MPInstant, Deathmatch01, StratCTF)

### A1. High — `Shared/Taunts.cpp`, `InitTaunts()`: custom taunt files never load correctly

The loader that reads `<TauntODFFile>_start.otf`, `_enter.otf`, ... (lines 638-680) has five
separate defects:

1. Line 652: `strncat(TauntFileName, TauntHeaders[TauntType], ...)` appends to the same buffer
   on every pass, so the second file is looked up as `Taunts_start.otf_enter.otf`, the third as
   `Taunts_start.otf_enter.otf_leave.otf`, and so on. Only `_start` can ever be found.
2. Lines 665-671: the parse loop writes `'\0'` over **every** character and pushes the same
   `start` pointer once per character. Result: N copies of an empty string, where N is the file
   size in bytes.
3. Line 676: `free(buffer)` runs once after the loop. It frees only the last buffer (the
   earlier ones leak) while `TauntList` still points into it, so printing a taunt reads freed
   memory.
4. Line 659: `buffer[bufSize] = '\0'` is written before the `if (buffer != NULL)` check.
5. Line 677: `CloseODF(TauntFileName)` closes a file that was never opened with `OpenODF`.

Because the old hard-coded taunt tables are commented out in this file, a map without
working taunt files has no taunts at all. VSR ships `VSR/Extras/Taunts/Taunts_start.otf` and
`Taunts_rand.otf`, so if the VSR DLLs use this loader, custom taunts are affected.

Fix: build each file name from the base name (`sprintf_s(name, "%s%s", base, header)`), keep
each loaded buffer alive for the session, split the buffer at `\r`/`\n` pushing a pointer to
the start of every non-empty line, and drop the `CloseODF` call.

### A2. High — `Shared/DllBase.cpp`, `PostRun()`: dangling mission pointers

Line 315 deletes `Mission` but leaves `Mission` and the per-world `Missions[]` slot pointing at
the freed object. Any later call from the exe into the DLL (another callback, or `Load()` after
`PostRun()`) uses freed memory. The instances for the other worlds are never freed.

Fix: store `Mission` back into `Missions[CurrentWorld]`, delete all three slots, set them and
`Mission` to `NULL`, and make every exported glue function return a safe default when
`Mission == NULL`.

### A3. High — `Instant/InstantMission.cpp` line 913: pilot ODF built with `%s` from a `char`

`sprintf_s(NewPlayerODF, "%spilo", m_HumanTeamRace)` passes the race letter where a string
pointer is expected: garbage ODF name or a crash when the map starts the player as a pilot.
Line 1237 of the same file already uses the correct `"%cspilo"`.

### A4. Medium — `Instant/InstantMission.cpp` line 908: pilot check reads the wrong handle

`GetObjInfo(h, Get_CFG, OldODFName)` uses the class member `h` (never set) instead of the
local `PlayerH` read three lines earlier, so the "map wants the player to start as a pilot"
branch does not work. Fix: `GetObjInfo(PlayerH, ...)`.

### A5. Medium — default stock AIP base name does not exist in BZCC

`Instant/InstantMission.cpp` line 22 (`kStockAIPNameBase = "stock13_"`) and
`MPInstant/MPInstant.cpp` line 254 fall back to `stock13_*.aip`. BZCC ships `stock_*.aip`
(`bz2r_res/AIPs/stock_if0.aip` etc.), so a map without a custom AIP base gives the CPU no plan.
Log: `SetAIP - cfg(stock13_if0.aip) team(5)` → `Planner Error: AIP file stock13_if0.aip not found`.
Fix: use `stock_`, and in `SetCPUAIPlan()` call `SetPlan()` only for a file that
`DoesFileExist()` confirms (line 123; MPInstant line 277).

### A6. Medium — `DeleteObject()` treats every non-human object as a CPU object

`Instant/InstantMission.cpp` lines 594 and 599, `MPInstant/MPInstant.cpp` lines 782 and 788.
Comm bunkers of **any** team except the human strat team (team 0, allies, other AI) decrement
`m_CPUCommBunkerCount`, and the counter can go negative. The counter gates the
anti-assault/late-game AIP switch (`(Type > AIPType3) && (m_CPUCommBunkerCount == 0)`), so the
CPU can get stuck on or skip those plans. In the same branch, any armory that dies clears
`m_HaveArmory`, so the CPU loses its armory weapon bonus while its own armory still stands.
Fix: do both only for the CPU team (`m_CompTeam` / `m_CPUTeamNumber`), never below 0.

### A7. Low — `Instant/InstantMission.cpp` line 875: `memset` clears 4 bytes

`memset(m_CustomAIPStr, 0, sizeof(m_CustomAIPStr))` takes the size of the pointer, not of the
64-byte buffer. Fix: `memset(m_CustomAIPStr, 0, m_CustomAIPStrLen)`.

### A8. Medium — `Deathmatch01/deathmatch01.cpp` line 1124: game type indexes past a table

`m_MissionType = ivar7 & 0xFF` is used as an index into `DMIsRaceSubtype[DMSUBTYPE_COUNT]`
(8 entries). Any value of 8 or more from a map `.inf` or the shell reads outside the array, and
the result decides race vs. non-race logic. Fix: clamp unknown values to `DMSubtype_Normal`.

### A9. Medium — `Deathmatch01/deathmatch01.cpp` line 447: unchecked team index

`m_TeamPos[3*i+0..2]` is written for every `i` from `GetFirstAlliedTeam(Team)` to
`GetLastAlliedTeam(Team)` without a range check. A negative or out-of-range team writes outside
`m_TeamPos`. The same loop pattern exists in StratInstant, StratCTF and Strategy02. Fix: skip
`i < 0 || i >= MAX_TEAMS`.

### A10. Low — `Shared/cintools.cpp` line 606: assignment in a condition

`else if (recordTime = 1000)` assigns instead of compares. Harmless in this spot (the branch is
only reached when `recordTime >= 1000`), but it is a typo. Fix: `>=`.

### A11. Medium — `Strategy02/Strategy02.cpp` lines 617-663: FFA ally value used as an index

The ally values read from ivar60 and ivar67-80 index `m_TeamHasCommander[]` without a range
check. A value below 0 or above 15 from a map `.inf` or the shell reads and writes outside the
array. Fix: treat values outside `0..MAX_TEAMS-1` as 0 (no ally) right after reading them.

### A12. High — `Strategy02/Strategy02.cpp` `ExecuteCheckIfGameOver()`, lines 1327-1460: FFA end of game

With teamplay off, the counting loop `for(i=0;i<MAX_TEAMS;i++)` over `AlliesFunctioning`
sits inside the outer team loop (inside `if(m_TeamIsSetUp[i])`, brace depth 3, despite the
indentation) and reuses `i`. After the first set-up team, `i` is 16: `m_HasAllies[16]` and
`m_AllyTeams[16]` are read past their arrays, `TeamIsFunctioning[16]` is written past the local
array, and the outer loop ends, so only the first team is ever checked. Every team without an
ally value also shares `AlliesFunctioning[0]` and counts as one side. Effect: when the first team
loses its base the game ends for everyone with "no bases", and other eliminations never produce
a winner. Fix: count after the team loop, by side: teams sharing an ally value > 0 are one side,
every other functioning team is its own side; the single remaining side wins.

### A13. Low — scav cleanup reads one past the scav list

`Instant/InstantMission.cpp` line 365, `MPInstant/MPInstant.cpp` line 428:
`for(; i<m_NumCPUScavs; ++i) m_CPUScavList[i] = m_CPUScavList[i+1];`. When all 15 scavs survive
the cull, the last pass reads `m_CPUScavList[15]`, one past the array. Fix: `i < m_NumCPUScavs - 1`.

### A14. Low — `MPInstant/MPInstant.cpp` line 1018: possible divide by zero

`m_TimeCount % (m_GameTPS - m_NumHumans + 1)` divides by zero when `CountPlayers()` equals the
turn rate plus one (11 players at 10 TPS). The 5-human MPI limit is only enforced by killing
extra players every 10 seconds. Fix: skip the bonus scrap when the period is 0 or less.

### A15. Low — "player joined" taunts never load

`Shared/Taunts.cpp` line 11: `TauntHeaders[1]` is `"_enter.otf"`, but BZCC and VSR ship
`Taunts_join.otf` (`bz2r_loc/bz2r_en`, `VSR/Extras/Taunts`), so `DoTaunt(TAUNTS_NewHuman)` never
has a line to print. Fix: `"_join.otf"`.

## B. VSR mod (workshop 1325933293)

### B1. High — VSR `LuaMission.dll` and `Strategy02.dll` export no Lua C API

The stock BZCC `Missions/LuaMission.dll` exports 147 Lua functions (`lua_*`, `luaL_*`,
`luaopen_*`). The VSR builds export only `GetMisnAPI`; Lua is linked in statically
(`lua51_lib.lib`). ExtraUtilities2 binds to the Lua C API of `LuaMission.dll` through
delay-load, so with VSR it fails with the "custom LuaMission.dll" error and cannot be used.
Fix: add the Lua API to the module definition (`.def`) of the VSR `LuaMission` (and, if Lua
scripts run inside it, `Strategy02`) the same way the stock project does. It is a project
setting, no code change.

### B2. Low — VSR `Instant.dll`: AIP file requested without an existence check

When `options.instant.string0` is empty (a map `.inf` without `options_instant_string0`, or a
map started outside the shell), the CPU plan becomes `i6_0.aip`, which does not exist.
Log: `SetAIP - cfg(i6_0.aip) team(6)` → `Planner Error: AIP file i6_0.aip not found` and the CPU
team stays idle. Fix: check `DoesFileExist()` and fall back to the stock AIP set.

### B3-B7. Low — documentation and text typos

- B3. `VSR Documents/Developer Notes/vsr-netvars.txt`, ivar31 entry: "so that ivar30 == 25 ->
  gravity==12.5" should say ivar31.
- B4. Thug/commander flags: `vsr-netvars.txt` documents ivar81-95, while `VSR Map Info/Map inf
  vars.txt` sets ivar80-94 for players 1-15. The 1.3.7.2 `Strategy02.cpp` reads ivar81-95 for
  teams 1-15 and uses ivar80 as team 15's ally value, so a map made from `Map inf vars.txt` that
  marks player 1 as a thug (`ivar80 = 1`) instead puts team 15 in alliance 1. Fix the map info
  document to ivar81-95 and check the FFA map `.inf` files built from it.
- B5. `VSR Documents/Developer Notes/VSR AIP Pathpoints.txt`: "stage5 - stage9: Enemy_3's stage
  points" should be stage7 - stage9.
- B6. `VSR/Config/Shell/bzshell_multi_VSRst.cfg` (and the other ST/FFA pages): label "Respawn
  Invulerability:" → "Invulnerability".
- B7. `1325933293.des`: "Vet Strat Recylcer Variant" → "Recycler".

## C. How these were found

- Reading the public 1.3.7.2 source and building it with MSVC v143 (`/W4 /analyze`) against the
  BZCC SDK.
- Comparing export tables of the shipped DLLs (`dumpbin /exports`).
- Running BZCC 2.0.206.10 with VSR data and reading the game logs in
  `Documents\My Games\Battlezone Combat Commander`.

## D. Open reports, not reproduced yet

### D1. High — commander hand-off (Ctrl+M) ends in a resync

VSR, map Supply Lanes, Oct 15, 2026. Commander A gave command to thug B so B could build
tech. B ordered the build and gave command back (Ctrl+M). When the constructor finished, B's
HUD switched to commander again, then dropped, and 4 players resynced. Chat:

```
>> B gave up base command
>> A took base command
FIXME: team 6 user has wrong DPID 00000001 vs 012F5D31
Checking gamestate of <third player>
Caution: player A may have invalid vehicles
```

Every one of these lines is an engine string (`bz2r_loc/localization_table.csv`: `Network:GaveCmdStr`, `TookCmdStr`, `TeamUserWrongDPIDStr`, `SyncError2Str`, `PossibleCheatStr`), so the hand-off and the failing check are in `battlezone2.exe`. Whether a mission DLL triggers it is not known yet.

Next step: Two humans on one team, any ST map. The commander gives command (Ctrl+M); the new commander orders a constructor to build; the command goes back (Ctrl+M) before the building is finished. Watch the former commander's HUD and the chat when the building completes. Repeat with stock Strategy02 (no VSR): a stock repro is an engine bug for the BZCC developers, a VSR-only repro points at the VSR DLL.

### D3. Medium — engine stops at mission start: `iface.dyndata` variable already exists

`battlezone2.exe` 2.0.185, `varsys.cpp(151)`, T-1112, Dec 15, 2026. One of 25 automated
launches (`battlezone2.exe /nointro /config VRV.cfg`, map Quarry, VRV mod data, fresh profile)
stopped 3.9 s after start, at run code INIT right after `Loading default fonts`, with the
engine error box:

```
e:\bigboat\bz2\source\core\utilsys\varsys.cpp(151)
Unable to create 'iface.dyndata.2A23A050.selected' since hash 0x5BEE0E10 already exists
abort() requested from 'e:\bigboat\bz2\source\core\system\debug.cpp':722
```

The mission DLL was not loaded yet (no VRV.log was written), and the same build started
normally in the other 24 launches. The hex part of the name looks like an object address. The error says the check is on the 32-bit hash, so either a stale variable of the same name (a freed control whose address is reused) or another name with the same hash would trigger it; which one is UNVERIFIED.

Next step: repeat the plain start in a loop, with stock data and with VRV data and a fresh
profile each time, to get a rate; check whether the variable name comes from a control address
and whether the old variable is deleted when its control is freed.
