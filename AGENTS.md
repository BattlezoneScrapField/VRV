# Native command input regression guard

For native input hooks, read `docs/DEVELOPMENT.md` (Native command ABI) before
changing the trampoline, callback, compiler flags, or its tests.

- x86 C++ `bool` defines AL only. Assembly consuming a bool callback must
  test AL; upper EAX bytes can be nonzero for false in optimized code.
- `tools/Test-EngineCommandInput.ps1` executes the actual trampoline under
  both debug and production release flags. Keep both builds and the dirty
  upper-EAX false/true controls. A debug-only PASS is insufficient.
- `build.cmd` runs this guard before producing DLLs; the shared CI runner
  runs it too. Do not bypass or weaken either boundary to make a build green.
- For an input fix, run the same final oracle against the broken preimage
  and the fixed implementation. Native Tab/Space/digits must retain original
  dispatch; preserve register/FP state, removal and repeated installation.
- Fixture success is separate from an owner's physical-key gameplay verdict.
  Identify the installed DLLs/configuration before attributing a recurrence.
- Never patch inside an `ApiSites` window (`src/shared/EngineApiProfile.h`).
  `engine185::Install` and `EngineCommandCaption` re-verify those bytes during
  a mission (Load follows InitialSetup for a `.bzn` with mission data); a patch
  there removes every event adapter, PreDamage included (T-818). Hook a later
  instruction boundary and extend the overlap check in `EngineEventsTests`.

# Player hotkeys

Every key VRV adds for a player gets a row in `$Hotkeys`
(`tools/New-InstantPages.ps1`), which makes the Hotkeys page (Esc > Play >
Hotkeys >> and the main menu's Options), and in the Hotkeys table of
`docs/CONTROLS.md`. `Test-EscapeMenu.ps1` fails when the two differ.

# Distribution output hygiene

Prevent obsolete generated packages from accumulating in `dist/`. Keep the
current Workshop payload, ZIP/checksum and publisher handoff, plus at most
one previous publisher generation for rollback. A fixed development preview
may be replaced in place. The publisher must clean its partial staging tree
on success and failure and remove orphan publisher stages under its exclusive
lease. Cleanup is limited to recognized producer-owned names beneath the
resolved `dist/staging` and `dist/archive` directories; reject links and leave
unclassified user files alone. Exercise this with `tools/Test-WorkshopOutputs.ps1`.

# Scratch files

Probe sources, tool output and redirections (`.pz.cpp`, `*.out`, `> 0`) go to
the session scratchpad or `%TEMP%`, never to the repository root. In `cmd`,
`2>0` and `> 0` create a file named `0`; write `2>nul`. `.gitignore` ignores
the names already seen (T-1106).

# Isolated game probes

Before launching `battlezone2.exe` with a temporary `/config`, read the
project's `bzcc-steam-relaunch-keeps-probe-config` knowledge card. Steam can
replace the PID returned by `Start-Process`. Keep the config through that
handoff and until the owned game actually exits. Use a unique profile and
exact process ownership; leave unrelated games and live logs alone.
