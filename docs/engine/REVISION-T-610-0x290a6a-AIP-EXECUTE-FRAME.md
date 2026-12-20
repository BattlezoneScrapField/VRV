> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x290a6a`
> Historical page: `AIP-EXECUTE-FRAME-0x290a6a.md`
> Historical page SHA-256: `b00245b0f2eeed05c2fb3b4ceb2797615dddb15001f5bf4c8d17e89664191374`
> Revision ticket: T-610

# AIP planner execute frame at `0x290a6a`

497 instructions in a 1632-byte body (`FUN_01070a6a`, RVA `0x290a6a`, VA `0x01070a6a`).
No register argument and no stack argument (`ret` with no operand); the body reads the
mission state from global `0x12a8e18` on every pass. The census records one caller,
`FUN_00e8018c` at `0xa0274`, and twenty-seven callees, among them the channel logger
`0x28d54a` eight times, the group record accessors `0x106bfae` / `0x106fbf3`, the four
plan predicates `0x106c163`, `0x106c0da`, `0x106c062`, `0x106bfd5`, the per-frame helpers
`0x1069bdb` / `0x106bd1c` / `0x106b5df`, the object dump `0x28f978` (documented separately)
and the commit selector `0x106d806`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `33db4cde94edbe4b5d96ad73c9a2790eccffd618e3491570f25924a2881aa7fb`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x290a6a.txt` (497
lines); census `evidence/deep/coverage/scout-t110-0x290a6a.json`.

<!-- procedure-contracts: 0x290a6a -->

## Contract

**Tick scheduling and the abort flag.** `0x1070a75` clears byte `0x13bb0b7`, the flag that
every later gate re-tests (`cmp byte ptr [0x13bb0b7], 0` / `jne 0x10710c5`, at
`0x1070e6c`, `0x1070e95`, `0x1070f11`, `0x1070fc8`) to leave the frame early. After
`0x106b5df` (`0x1070a7b`) the clock `[0x12a8e18]+0x60` is compared against the last
scheduled tick `0x13dc020`; a smaller clock exits at `0x10710c5`. Otherwise
`0x1070a95`–`0x1070aad` computes the next boundary as a multiple of the frames-per-tick
`[+0xc4]` — `lea esi, [esi+ecx*2]`, `cdq` / `idiv ecx`, `sub esi, edx` — and stores it.

**Handler-table probe.** `0x1070ab3`–`0x1070ac1` walks the handler table from `0x13cbc20`
in 0x1000-byte steps to `0x13dbc20` looking for a non-zero slot; on a hit it calls
`0xefde4d` with `cl = 0` (`0x1070ac5`–`0x1070ac7`). An all-zero table skips the call.

**Rate limits.** `0x1070ad5`–`0x1070aee` sets the 10-tick flag at `[ebp-2]` and refreshes
`0xb6b9f78` to `clock + 10 * framesPerTick` whenever the clock reaches it. `0x1070af1`–
`0x1070b07` indexes the frame table `0x129aa24` by `(clock & 0x1ff) * 2` and caches
`[eax + ecx*8 + 4]` at `[ebp-0x38]`, the per-frame rotation value used later at
`0x1070d1b`.

**Per-team pass (16 teams).** The loop head is `0x1070b0a` with its back-edge at
`0x1071090` (`cmp esi, 0x10` / `jl 0x1070b0a`), so it iterates `esi = 0..0xf`; the team
block is `esi * 0x1000 + 0x13cbc20` and a zero head word `[ebx]` skips the team
(`0x1070b18`, `je 0x1071089`). Before the pass, global `0x1245d04` (the watched plan
index) seeds the debug slot when it names this team: `0x13cb660 = 0`, and
`0x13cb67c = 0x11c9804` = `<No busy plans. Zzzz...>` (`0x1070b2e`–`0x1070b35`).

**Frame pokes.** `0x1070b3f`–`0x1070b59` sets the `dl` argument from `0x126b356` and a
`0xfcad2a` call whose result is compared with `0xfffffc22`; the alternative arm derives
`dl` from `clock` versus `0xb6b9f7c`. `0x106f978(esi, dl)` (`0x1070b6a`) is the object
dump. `0x1070b78`–`0x1070b9d` writes the seed globals `0x12a2ecc`
(`[ebp-0x38] + esi`) and `0x12a2ec8` (that value `& 0xfff`) and calls
`0x1069bdb(2 * framesPerTick)`. The 10-tick flag drives `0x106bd1c(esi)` at `0x1070bb0`.

**Per-team budget and cooldown.** `0x1070bbb`–`0x1070bc6` loads the team descriptor at
`esi * 0x54`: `[+0x65fecf8]` is a limit and `[+0x65fed00]` the next-allowed clock. When
`limit > 0` and the clock has passed, `[eax]` is incremented by the limit and clamped to
`[eax+4]` (`0x1070be3`–`0x1070bec`), and the cooldown is recomputed as
`clock + (int)(float[+0x65fecfc] * float[[0x12a8e18]+0xc8] + [0x11fd1d4])`
(`0x1070bee`–`0x1070c16`). `0x1070c1c`–`0x1070c46` expires the per-team script slots
`0x13cb620` / `0x13cb700` / `0x13cb740` once `clock > [0x13cb700] + 0x12c`.

**Comparison teams.** `0x1070c4d`–`0x1070ca5` scans team indices `1..0x10` for one whose
`[+0x20]` is zero, else falls back to index 1 when `esi == 6` and to 6 otherwise
(`0x1070c79`). The pair of entries from the table `0x126d940` yields four operands each at
`[+0]`, `[+4]`, `[+8]`, `[+0xc]`, cached at `[ebp-0x1c]`/`[ebp-0x18]`/`[ebp-0x24]`/
`[ebp-0x20]` (this team) and `[ebp-0x2c]`/`[ebp-0x28]`/`[ebp-0x34]`/`[ebp-0x30]`
(the comparison team) at `0x1070ca2`–`0x1070ce7`.

**Plan scan (0x400 slots).** `0x1070cec`–`0x1070cfe` seeds the best priority
`[ebp-0x14] = 0x7fffffff` and walks the team's slot array, skipping nulls. `0x1070d14`–
`0x1070d2b` writes the scan cursor `(esi << 0xa) + slot + rotation` to `0x12a2ecc` and
that cursor `& 0xfff` to `0x12a2ec8`. `0x106bfae(esi)` returns the group record; its
`[+4]` state dispatches three ways:

- `1` → `0x1070db1` logs `0x11c984c` = `Loop Group: priority(%d) inProgress(%d)
  curPlan(%d)...` and advances through `0x106fbf3`;
- `0` → `0x1070f41` logs `0x11c9884` = `\n%.2f %d-%s-%s: ` with the group fields at
  `+0xb0`, `+0x98`, `+0xd8`, and falls through to the same predicate chain;
- anything else → `0x1070fe5` logs `0x11c9898` = `... Not satisfied.\n`.

**Plan execution.** Both real arms log `0x11c98ac` = `Execute - section(%s) planType(%s)
priority(%d)...` (sites `0x1070dff` and `0x1070eb8`) and then require all four predicates
to pass — `0x106c163`, `0x106c0da`, `0x106c062`, `0x106bfd5`, called with the cached
operand pairs at `0x1070e15`, `0x1070e2a`, `0x1070e3f`, `0x1070e54` and again at
`0x1070ece`, `0x1070edf`, `0x1070ef0`, `0x1070f01` — before the virtual dispatch
`call dword ptr [eax+0x14]` (`0x1070e65`, `0x1070f0e`). A non-zero result from that call
increments the group cursor `[edi+0xc]` and wraps it to zero when it reaches the group
count (`0x1070e79`–`0x1070e8c`). The `[ebx+0x55]` override at `0x1070fbb` forces the
success flag via `cmovne`.

**Watched-plan telemetry.** At `0x1070ffd`–`0x107100c` the body compares `0x1245d04`
with the team index and, on a match, stores the plan's vtable `[+0x1c]` result into
`0x13cb67c` and `[ebx+0x10]` into `0x13cb664`.

**Scan end and commit.** `0x107101c` stops the walk at `0x400` accumulated slots; that arm
logs `0x11c9908` = `Ended plan scan. Resetting try counts.\n` (`0x1071046`) and calls
vtable `[+0x18]` on every non-null slot to clear the group's 0x400 entries
(`0x1071052`–`0x1071065`). When the best priority still differs from `0x7fffffff`, the
failed early-out arm at `0x1071070` commits it through `0x106d806(esi, best)`.

**Tail.** `0x1071096`–`0x10710c0` refreshes `0xb6b9f7c` to `clock + 30 * framesPerTick`
and `0xb6b9f80` to `clock + 2 * framesPerTick`. Epilogue `0x10710c5`–`0x10710c9`.

## Acceptance

`python tools/research_batch.py --rva 0x290a6a --allow-described --full`: the start is an
inventory procedure start, the slice re-hashes to the census `body_sha256`
`33db4cde94edbe4b5d96ad73c9a2790eccffd618e3491570f25924a2881aa7fb`, and it decodes to 497
instructions with 0 undecoded bytes. All twenty-seven call sites appear in the census
`calls` list and the single inbound site `0xa0274` in `callers`.

## What remains unknown

- The four plan predicates `0x106c163`, `0x106c0da`, `0x106c062`, `0x106bfd5` are called
  with two stack operands each and only their boolean results are observable here, so the
  individual conditions they impose are outside this body.
- The group-record state at `[+4]` is mapped by observation only: `1` takes the
  `Loop Group` logging arm and `0` the `%.2f` arm; the remaining values are lumped into the
  `... Not satisfied.` arm and are not enumerated.
- `0xefde4d`'s `cl = 0` argument and `0xfcad2a`'s `0xfffffc22` comparison are recorded as
  literals; no meaning (initialise, WAIT timeout, and so on) is asserted.
- The `0x434e...`-style team and section semantics of the `+0x98` / `+0xd8` / `+0xb0`
  group fields are not decided by these bytes; only the format placeholders are measured.
- `0xb6b9f7c` and `0xb6b9f80` are rate-limit stamps with 30x and 2x tick periods here; the
  bodies that also write them are outside this batch.
- The early exit at `0x10710c5` is shared by the abort flag and by the clock gate; this
  page does not claim they are distinguishable by the caller.
- No GPU candidate contributed to any claim here.
