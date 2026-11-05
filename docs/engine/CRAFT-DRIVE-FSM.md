# Craft drive/command state machine on the entity record: `0xa6fd1`

The [coverage ledger](COVERAGE.md) ranks this body in its gap because it carries no `__FILE__`
literal and no module-binding string, so attribution does not place it and its evidence is numeric.
It is a seven-state drive/behaviour state machine over `ECX`-passed entity record: each state
measures distance to a target entity with squared-distance compares against per-entity range
parameters, gates progress on turn counters owned by the [world/turn manager global
`0x12a8e18`](NETWORK-LAG.md), transitions the record by writing a small motion-mode opcode set
(`0`, `2`, `4`, `5`, `6`, `8`, `0x13`), and (re)issues named commands — the `idle`/`attack` string
literals pushed through the [ODF name-lookup helper](ODF.md) `0x110dd81` and handed to the entity
command setter `0x1099c50`. The `idle`-literal treatment matches the measured shape of the sibling
[camera/craft class pages](FUN3D-CRAFTCLASS.md) — same helper, same immediately-preceding fields
(`+0x24c` flag, `+0x258` counter, `+0x27c` `1.0f`).

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0xa6fd1.txt` (418 lines),
census record at `evidence/deep/coverage/scout-t61-0xa6fd1.json`.
Regenerate both with `python evidence/deep/coverage/scout-t61-capture.py`.

## Contract

#### `0xa6fd1` — entity drive/command state machine tick (1,819 bytes)

Inventory name `FUN_00e86fd1`; body SHA-256 `d2dd6dc1174ad09fa72575666a57e2cc244efadf5cbb293a9e17e2df90295dab`;
418 decoded instructions over 1,819 bytes; 40 call instructions over 16 distinct direct targets —
38 direct `call` sites plus 2 indirect sites, both the import slot `[0x11337d8]` used as the CRT
`sqrt`; 50 conditional jumps, 23 direct jumps, one bare `ret` at `0xe87224`
(the single epilogue `0xe8721e` exit). Two string operands: `idle` at `0x11860ac` and `attack` at
`0x11860c8`. No direct caller in the linear decode — the body is a virtual-method-style tick.

**Calling convention (pinned).** Fastcall pointer entry: `ECX` is the owning entity record, saved
to `EDI` at `0xe86fdd`. All state lives on that record. The stack holds only `0xc` locals
(`and esp, -8` + `sub esp, 0xc`); `EBX` first receives `2` from the dispatch chain at `0xe87000`
and keeps it for two shared exits (`0xe8723a` writes the mode `2` from it).

**Fields of the entity record measured here.** `+0x11c` current FSM state byte; `+0x12c`
motion-mode opcode the state machine writes; `+0x120` current target entity pointer, `+0x124`
next/ordered target pointer and `+0xb4` last-issued target pointer; `+0x14` the entity's own
object pointer used for position fetches; `+0x1c`/`+0x20`/`+0x24` saved 2D target point; `+0x158`
/`+0x159`/`+0x15a` three boolean mode bytes tested in every distance gate; `+0x9c` a saved command
object pointer; `+0xd4` cooldown/next-turn counter, `+0x164`/`+0x168`/`+0x16c` stored turn and
timer fields, `+0x170` a float threshold source.

**State dispatch (pinned).** The entry loads `[edi + 0x11c]` and compares it directly against
`0x13` (`0xe86fe5`, `je` exit). A subtractive chain with the one-instruction jumps then tests
exactly these values, each pinning a state handler; anything not listed falls out of the chain
into `jne 0xe8721e` at `0xe87028` (the same exit the `0x13` test uses):

| state | handler | behaviour first measured |
|---|---|---|
| `1` | `0xe876a5` | mode-Rewriter between `6`/`5`/`4` via the three boolean mode bytes |
| `2` | `0xe875e8` | distance² to the saved 2D point `[edi+0x1c..0x24]` |
| `4` | `0xe8741b` | distance² to the current target `[edi+0x120]` threat gate |
| `5` | `0xe87259` | target pose copied into `[edi+0x1c..0x24]`, mode `2` / `0x13` |
| `6` | `0xe87225` | turn-guard check, then `0xe869d2` (waiting) or `0xe86ca7`→`0xe86be4`→`0xec7c2b` (ready) |
| `8` | `0xe870b5` | far-gate on the current target `[edi+0x120]` |
| `9` | `0xe8702e` | distance² to the ordered target `[edi+0x124]` with `0xec882e`+`0xec88a1` on success |
| `0x13`/other | `0xe8721e` | exit unchanged |

**Distance gates (pinned).** Distance is measured as squared dy² + dx² of `[/target +0x30]` and
`[/target +0x38]` fetched through the unit-position helper `0xdeabb1` (the same
`[+0x30]`/`[+8]`-relative pattern every other drive page uses). Threshold reach per state:

| state | threshold source | fall/swing |
|---|---|---|
| `9` | `[0x11fd628]` or `[/entity +0x478+0x31c4]` squared | beyond → cooldown exit `0xe871e9` |
| `8` | `[0x11fd6e0]` | beyond → `[edi+0x15a]=0`, re-order `0xe876dd` (mode `4`) |
| `4` | `[0x11fd648]` or `[/entity +0x478+0x31b4]` squared, then `[0x11fd6c8]` then CRT `sqrt` at `[0x11337d8]` vs `[0x11fd520]` | inside → dec `[/edi+0xd4]`, on underflow attack-arrange, else mode `8`/`2` |
| `2` | `[0x11fd5a8]` or `[/entity +0x478+0x31c8]` squared (when `[/edi+0x158]`), `[0x11fd680]` (when `[/edi+0x159]`) | same structure |

The twice-used `cvtps2pd xmm0, xmm1` + `movsd [esp]` + `call [0x11337d8]` sequence pins the CRT
`sqrt` import; the result is subtracted by `[/entity +0x31b4]` and `[/target +0x488]` — an
altitude/height offset pair — before the final `comiss` in both offset treatments.

**World/turn manager coupling (pinned).** Every cooldown and timer write reads the global
`[0x12a8e18]` — the [documented turn/world manager](NETWORK-LAG.md) (`Wallclock +0x78`,
join-turn `+0x60`, per-turn float `+0xc8` seen in [`FUN3D-CRAFT-YAW-TORQUE`](FUN3D-CRAFT-YAW-TORQUE.md)).
Two identical companions appear in states `4` and `8`: if `[ctx +0x60] <= [/edi+0xd4]` the turn
has not advanced and the drive reverts to its latch; otherwise `[/tgt+0x2e0]` is stored to
`[/edi+0x164]`, and a fresh next-turn is computed as `trunc([ctx +0xc8] × [0x11fd5fc] + [0x11fd1d4])`
+ `[ctx +0x60]` into `[/edi+0x168]` with `[/edi+0xd4]` cleared to `0`. The twin blocks are at
`0xe874bc..0xe874fa` (state `4`) and `0xe87122..0xe8716b` (state `8`); they are byte-equivalent
apart from the `[/edi+0xd4] = ebx` register save at `0xe87165`. Wait-stat expiry worth pinning:
`[/edi+0x16c]` is the second-strike guard in state `8` — beyond it the body calls `0xe86929` and
falls into `0xe8723a` (mode `2` from `ebx`).

**Command-issuing shape (pinned, three copies).** Where a state must (re)issue a command it uses
this exact sequence — push `0`, push a literal, call the [name-lookup](ODF.md) `0x110dd81`
(GetODFChar-style), push its `AL`/`EAX` result, `ecx = [/edi+0x14]`, call `0x1099c50`, and then
`or [/entity +0x24c], 1`, store `0` (or `1` at `0xe873cd`) into `[/entity +0x258]`, store `1.0f`
into `[/entity +0x27c]`:

| literal | site | state reached from | purpose measured |
|---|---|---|---|
| `idle` `0x11860ac` | `0xe87193` | state `8` wait expiry | re-issue idle |
| `0x11860c4` | `0xe87268` | state `5` entry (pose save start) | re-issue idle-family order on re-entry |
| `attack` `0x11860c8` | `0xe873a6` | state `5`, when proximity crosses the `[0x11fd520]` bound and `[/edi+0xd4]` underflows | enter attack |

The `0x11860c4` literal is the one string operand the [ledger's string census](GAP-TOP.md) does
not name; it lives between `idle` and `attack` in the same string pool and is used with the same
command shape, so it is reported as an unnamed order literal rather than reconstructed by guess.
This is the same shape the [craft-class page](FUN3D-CRAFTCLASS.md) documents for the `walk`
literal at `0x11860b4`, which is why the command shape is stated as measured rather than
inferred.

**Exit matrix (pinned).** Seven exits carry the mode/method decisions; all converge on the single
`leave`-style epilogue at `0xe8721e`:

| exit | writes |
|---|---|
| `0xe8721e` | none (pure return) |
| `0xe87214` | `[/edi+0x12c] = 6` |
| `0xe8723a` | `[/edi+0x12c] = ebx` (= `2`, from the dispatch chain) |
| `0xe876d1` | `[/edi+0x120] = [/edi+0x124]`, `[/edi+0x12c] = 4` |
| `0xe875bf` (via `0xe8766f`) | `[/edi+0x120] = [/edi+0x124]`, `[/edi+0x12c] = 8` |
| `0xe871e9` | next-turn into `[/edi+0xd4]` from `[ctx +0xc8] × [0x11fd588]` then `[/edi+0x12c] = 6` through `0xe87214` |
| `0xe87482` | `[/edi+0x12c] = 0x13` (immediate exit-state write when the target pointer goes null past the pose fetch) |

**State-4 remaining path (measured).** If the turn guard fails and `byte [0x129aa0e]` is clear
(the [`CRAFT-YAW-TORQUE`](FUN3D-CRAFT-YAW-TORQUE.md)-adjacent boolean, also flipped by the
documented flag dispatcher), the body calls `0xe86860` (boolean, one string/pool touch through
`[/edi+0x9c]`); when it reports falsity the command object at `[/edi+0x9c]` is destroyed via
`0xea0559` and the `[/tgt+0x2e0]`-to-`[/edi+0x164]` companion runs with `[/edi+0x9c]` cleared to
`0`. When the threat gate then still holds the body continues to the altitude gate, and inside it
sets `[/edi+0x120] = [/edi+0x124]` with mode `8` — the *ordered* target takes over only when the
current one is close enough vertically, otherwise the body settles through `0xe86ca7` →
`0xe86be4` → `0xe875dc` → (fs `0xe86be4` exit captured) `0xec7cbc`.

**What the bytes do not settle.** The body shows no caller and no `__FILE__` string: which class
owns this tick — and therefore what `[edi+0x11c]` states are called from where — is unestablished
from the bytes. The semantic gloss on the mode opcode set (`0`/`2`/`4`/`5`/`6`/`8`/`0x13` as
motion terms such as idle/turn/approach/brake) is *inference from shape*, not read off the bytes;
address-level facts in this page are measured.

## Bound addresses

| VA | role |
|---|---|
| `0xe86fd1` | entry |
| `0xe8721e` | single epilogue/exit |
| `0xe86fe5`–`0xe87028` | state dispatch subtractive chain |
| `0xe8702e`, `0xe870b5`, `0xe87225`, `0xe87259`, `0xe8741b`, `0xe875e8`, `0xe876a5` | state handlers `9`, `8`, `6`, `5`, `4`, `2`, `1` |
| `0xe871e9`, `0xe87214`, `0xe8723a`, `0xe875bf`, `0xe876d1`, `0xe87482` | mode-deciding exits |
| `0xe874bc`, `0xe87122` | the two companion next-turn timers |
| `0x11860ac`, `0x11860c4`, `0x11860c8` | `idle`, unnamed order literal, `attack` |
| `0x11337d8` | CRT `sqrt` import slot (twice) |
| `0x12a8e18` | turn/world manager global |

## Regenerate

```
python evidence/deep/coverage/scout-t61-capture.py
python tools/coverage_ledger.py
```
