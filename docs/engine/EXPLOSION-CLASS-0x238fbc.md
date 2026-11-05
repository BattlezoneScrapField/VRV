# ExplosionClass ODF loader at `0x238fbc`

This body is the `ExplosionClass` constructor that turns one parsed ODF block into
the explosion record the runtime detonates: particle emitter slots, the explosion
sound, per-damage-class values normalised against the nominal value, the kick
impulse, and the chunk-scrap carry. It is the base-class half of every explosion
in the game, and the `QuakeBlastClass` constructor `FUN_00eac425` calls it first
before installing its own vtable and its own `QuakeBlast*` keys.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Image base `0xde0000`; code addresses are RVAs and bracketed globals, tables and
imports are VAs. Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x238fbc.txt` (464 lines), census at
`evidence/deep/coverage/scout-t89-0x238fbc.json`. Regenerate both with
`python evidence/deep/coverage/scout-capture.py --ticket T-89 --rva 0x238fbc --span 0x7bb`.

<!-- procedure-contracts: 0x238fbc -->

## Contract

#### RVA `0x238fbc` (VA `0x1018fbc`) — `ExplosionClass` ODF constructor

**Identity (pinned by RTTI, not by symbol).** The primary vtable installed at
`0x238ffe` is `0x11c02ac`; its complete-object-locator at `0x120cf30` points at
TypeDescriptor `0x125a994`, whose name is `. ?AVExplosionClass@@`. The base
constructor called first is `FUN_00fd1fec` (`0x238fe7`), which installs vtable
`0x11b6f94` → `. ?AVEntityClass@@`. The retained `.rdata` next to the vtable
names the translation unit: `e:\bigboat\bz2\source\fun3d\explosionclass.cpp`
(at VA `0x11c021c`), and the class registration label `explosion` sits at
`0x11c01a8`.

**Inventory row versus body (KL-001).** The inventory row for this procedure is
1,671 bytes (`0x238fbc`–`0x239643`); body SHA-256
`f9ff73636b86c534d58a911b08e4cef40213f56b4028d2e060188c877bbebb67`. The body
does not stop there: the linear decode runs on to the only `ret`, a `ret 8` at
`0x239774`, so the true span is 1,979 bytes (`0x7bb`), 464 instructions, body
SHA-256 `24cfc5a593e433cc59cda145a4316c5c4de96dd0c0f82febd7db26696336288f`.
The 308 bytes the row leaves out (`0x239643`–`0x239777`) hold the derived-radius
math, the byte flags, the chunk fields and the epilogue; the page describes them
because they are the same prologue/epilogue pair, not because the row claims
them. This is the KL-001 shape again: a row boundary, not a symbol boundary.

**Calling convention (pinned).** `ECX` is the object being constructed and is
copied to `EBX` at `0x238fcb`. The two stack arguments are `[ebp+8]`, the parsed
ODF object (`EDI`), and `[ebp+0xc]`, forwarded to the base constructor. The
epilogue is `ret 8`, so both are caller-cleaned. The prologue is
`__EH_prolog3_GS` (`0xe53a29`, unwind table `0x1128af4`, 0x1a4 bytes of frame)
and the exit is `__EH_epilog3` (`0xe539d3`) followed by `ret 8`.

**Getter set.** Every ODF read goes through `ECX = [obj+0xac]` (the file/paramdb
owner), `EDX = 0x76b72084`, and a stack triple `(key, out, default)`. That
constant is not opaque: it is the engine CRC-32 of the block name
`ExplosionClass` (`0x76b72084`), so every read below is scoped to the
`[ExplosionClass]` block of the ODF. The accessors used are `FUN_00f4aad6`
(integer), `FUN_00f4aa9f` (long, used for the chunk scrap value),
`FUN_00f4b0a5` (float, eleven calls), `FUN_00f4b037` (byte, two calls),
`FUN_00f4ac31` (string, 64-byte buffer) and `FUN_00f4ace9` (Class reference,
three calls). Their second accessor argument is always a stack slot holding the
current value of the source object as the default, so a missing key keeps the
template's value rather than zeroing it.

**Fixed keys (pinned, each matched to a real corpus ODF).** Hashing the shipped
property names with the engine routine (`FUN_0110dd81`, polynomial `0x04c11db7`,
msb-first, case-folded) reproduces every immediate key in this body exactly:

| key site | offset | key | name | type |
|---|---|---|---|---|
| `0x23901b` | `+0x610` | `0xe012c0c0` | `particleTypes` | int |
| `0x239330` | `+0x954` | `0x58e63ce8` | `explSound` | 64-byte string |
| `0x23936f` | `+0x998` | `0x3fd6a1fb` | `damageRadius` | float |
| `0x23939b` | `+0x99c` | `0xad9a37c1` | `damageValue(N)` | float |
| `0x2393d1` | `+0x9a4` | `0x0d68a9ce` | `damageValue(L)` | float |
| `0x23942c` | `+0x9a8` | `0x484c8867` | `damageValue(H)` | float |
| `0x239491` | `+0x9b0` | `0xa0be0ff5` | `damageValue(S)` | float |
| `0x2394ec` | `+0x9b4` | `0x8720ea9c` | `damageValue(D)` | float |
| `0x239547` | `+0x9b8` | `0x101d0ae9` | `damageValue(A)` | float |
| `0x2395a2` | `+0x9bc` | `0xba0ddde2` | `kickRadius` | float |
| `0x2395cd` | `+0x9c0` | `0x7fc46cb4` | `kickOmega` | float |
| `0x2395f8` | `+0x9c4` | `0x81cf2aba` | `kickVeloc` | float |
| `0x239662` | `+0x9e4` | `0x78bc521c` | `StartUpright` | byte |
| `0x239683` | `+0x9e0` | `0x38bae069` | `FriendlyFireDamage` | byte |
| `0x2396af` | `+0x9d8` | `0x5851e979` | `ChunkExplodeHeight` | float |
| `0x2396e1` | `+0x9dc` | `0xcad2bbd5` | `ChunkScrapValue` | long |
| `0x23971d` | `+0x9e8` | `0x8040339b` | `ChunkScrapClass1` | class |
| `0x23973f` | `+0x9ec` | `0x8d031542` | `ChunkScrapClass2` | class |
| `0x239760` | `+0x9f0` | `0x89c208f5` | `ChunkScrapClass3` | class |

The corpus agrees on the spellings: `damageValue(N)`, `damageValue(L)` and the
rest appear in that parenthesised form in the shipped `xvehxpl.odf`
(`corpus/local/game/bz2r_res/baked/Effects/Explosions/Common/xvehxpl.odf`),
alongside `explSound = "xcar.wav"`, `damageRadius = 30.0`, `kickRadius = 60.0`,
`kickOmega = 3.0`, `kickVeloc = 5.0` and `particleTypes = 14`.

**Particle slots (16 maximum, pinned).** `memset(obj+0x610, 0, 0x3d8)` at
`0x239004` clears the whole per-particle region first, so an ODF that names fewer
particles than the object holds leaves zeros behind. `particleTypes` is read
into `+0x610` with the template's own count as default, then clamped: a value
greater than `16` is replaced by `16` (`cmp eax, 16` / `jle` / store at
`0x239031`). A value of zero or less skips the loop entirely (`jle 0x1019310`).

**The per-particle loop `0x23907e`–`0x239304`.** For `i = 1 .. count` the body
formats six names with the retained `.rdata` templates, hashes each, and reads
the matching property:

| format string | VA | accessor | destination | stride |
|---|---|---|---|---|
| `particleClass%d` | `0x11c01c4` | `FUN_00f49255` | `+0x9f4` | 4 |
| `particleCount%d` | `0x11c01b4` | `FUN_00f4aa9f` | `+0x614` | 4 |
| `particlePosVar%d` | `0x11c01e4` | `FUN_00f4a83c` | `+0x654` | 12 |
| `particleVeloc%d` | `0x11c01d4` | `FUN_00f4a83c` | `+0x714` | 12 |
| `particleBias%d` | `0x11c020c` | `FUN_00f4a83c` | `+0x7d4` | 12 |
| `particleInherit%d` | `0x11c01f8` | `FUN_00f4a83c` | `+0x894` | 12 |

The five `particleTypes`-sized arrays tile the cleared region with no gap:
`+0x614` (count) then `+0x654` (position variance), `+0x714` (velocity),
`+0x7d4` (bias) and `+0x894` (inherit), each 192 bytes for sixteen slots, ending
exactly where `explSound` begins at `+0x954`. One running vector pointer starts
at `obj+0x714` and advances by 12 per iteration; the four vector destinations
are its `-0xc0`, `+0`, `+0xc0` and `+0x180` offsets (`0x23918d`, `0x2391d9`,
`0x239247`, `0x2392a7`), while `+0x9f4` and `+0x614` are carried as their own
dword pointers. The vector getter is the `sscanf("%f %f %f")` reader at
`0x11a1ed0`, matching the `"0.1 0.1 0.1"` form the corpus uses. Three loop
counters move together (`0x2392dc`, `0x2392e3`, `0x2392ea`) and the index is
compared against `[obj+0x610]` at `0x2392fe`.

**Why no compile-time key exists for these (pinned negative).** Unlike the
twenty fixed keys, every per-particle key is built at runtime: the four words
pushed to the hash routine are the formatted name buffer, a zero, a
`this + constant` address (`EBX`-relative, e.g. `obj+0x614` at `0x239141`) and a
loaded field of the template (`[edi+...]`, e.g. `0x239134`). Two of the four
arguments are instance addresses, so the resulting key depends on where the
object lives in memory. That is why no immediate in this loop matches a key
table and why the page records the mechanism rather than a constant.

**Damage normalisation (pinned).** `damageValue(N)` is read into `+0x99c` and is
then used as the divisor for the other five classes, while `+0x9a0` is a hard
`1.0f` (`0x2393a8`) standing for the normalised nominal case. For each of
`L`, `H`, `S`, `D`, `A` the body does the same three steps: read the value with
`+0x9a4`/`+0x9a8`/`+0x9b0`/`+0x9b4`/`+0x9b8` as the default; `test al` for key
presence; if present and the divisor is greater than `0.0` (`0x11fd04c`) divide
the class value by it, otherwise store `0.0f` (`xorps`). The five exits are at
`0x239404`, `0x23945f`, `0x2394c4`, `0x23951f` and `0x23957a`. So
`+0x9a4..+0x9b8` hold fractions of `damageValue(N)` (for `xvehxpl.odf`
`L = 0.7`, `H = 0.4`, `S = 0.7`, `D = 1.0`, `A = 0.25`), not raw ODF values.

**Derived radii (pinned).** After the kick reads:

| field | source | operation |
|---|---|---|
| `+0x9c8` | `damageRadius` | `x * x` (`0x23960a`) |
| `+0x9cc` | `+0x9c8` | `* 0.04` (`0x11fd138`, `0x23961c`) |
| `+0x9d0` | `kickRadius` | `x * x` (`0x239635`) |
| `+0x9d4` | `+0x9d0` | `* 0.04` (`0x239643`) |

The squares and the 4% band are what `FUN_0101888b` consumes at `0x238904`
(`subss xmm2, [eax+0x9cc]`, `comiss xmm3`) when it decides how far along the
falloff a target sits, so these four fields are the damage-falloff geometry
rather than bookkeeping.

**Kick and chunk tail (pinned).** `kickOmega` and `kickVeloc` are stored raw at
`+0x9c0` and `+0x9c4` (no normalisation, unlike the damage classes).
`StartUpright` and `FriendlyFireDamage` are byte reads into `+0x9e4` and
`+0x9e0`. `ChunkExplodeHeight` goes through `maxss` against `0.0` at `0x2396c3`,
so a negative ODF value is clamped up before the store at `0x2396d6`.
`ChunkScrapValue` is a long into `+0x9dc`. The three `ChunkScrapClass*` slots at
`+0x9e8`, `+0x9ec` and `+0x9f0` are zeroed with `xor ecx, ecx` at `0x2396f9`
before their class lookups, so a missing class leaves a null reference rather
than the template's pointer. The body then returns `EAX = EBX` (the constructed
object) through `__EH_epilog3` and `ret 8`.

**Callers (pinned).** Two direct call sites reach this body:

| site | owner | what the caller is |
|---|---|---|
| `0xcc43d` | `FUN_00eac425` (`0xcc425`, 369 bytes) | `QuakeBlastClass` constructor: calls this body, then installs vtable `0x118b780` → `. ?AVQuakeBlastClass@@` at `0xcc451` and clears `obj+0xa40` for 7 dwords (`rep stosd`, `0xcc459`), i.e. it appends its own fields to the `ExplosionClass` layout |
| `0x238a29` | unattributed | the `ExplosionClass` allocation factory: `operator new(0xa40)` through `0xe52e5d`, `memset`, then this body, then `ret 4` |

The second call site has no inventory row of its own: the factory spans
`0x2389f5`–`0x238a35` inside an unattributed 136-byte gap between the rows at
`0x23888b` and `0x238a36`. That gap also holds a second factory at `0x2389ae`
that allocates `0x420` bytes and calls `FUN_01017e44`. Both are reachable only
through the `ExplosionClass` vtable: slot 1 is `0x010189ae` and slot 10 is
`0x010189f5`, with slots 0, 5 and 9 filled by `FUN_00e1cf18`, `FUN_00deca70` and
`FUN_01019777`.

**Callees (pinned).** Forty-three direct calls over fourteen targets:
`FUN_00f4b0a5` ×11, `FUN_0110dd81` ×7, `FUN_00dec1e0` ×6, `FUN_00f4a83c` ×4,
`FUN_00f4ace9` ×3, `memset` ×2, `FUN_00f4aa9f` ×2, `FUN_00f4b037` ×2, and one
each of `__EH_prolog3_GS`, `FUN_00fd1fec`, `FUN_00f4aad6`, `FUN_00f49255`,
`FUN_00f4ac31` and `__EH_epilog3`. `FUN_00dec1e0` is the `sprintf`-shape
formatter that writes the six per-particle names into stack buffers.

**What the bytes do not settle.** The engine CRC is confirmed for all twenty
fixed keys, but the exact four-word composition fed to `FUN_0110dd81` inside the
particle loop is recorded as addresses plus field loads, not as a decoded string
concatenation. The semantics of `FUN_00f49255` (the class-name-plus-count
reader used for `particleClass%d`) are inferred from its call site and its
`ECX`/`EDX`/key shape, not from a name. The two unattributed factories have no
inventory row, so their byte counts are measured from the gap, not from a row.
No procedure was executed and no explosion was detonated at runtime; every claim
above is a static reading of the capture at the SHA-256 stated at the top.

## Bound addresses

Entries below are RVAs for code and VAs for data.

| address | role |
|---|---|
| `0x238fbc` | entry; `ECX` = object, `[ebp+8]` = parsed ODF, `[ebp+0xc]` forwarded to base |
| `0x238fc6` | `__EH_prolog3_GS`, unwind `0x1128af4`, frame `0x1a4` |
| `0x238fe7` | `FUN_00fd1fec`, `EntityClass` base constructor (vtable `0x11b6f94`) |
| `0x238ffe` | primary vtable `0x11c02ac` → `. ?AVExplosionClass@@` |
| `0x239004` | `memset(obj+0x610, 0, 0x3d8)` — particle region cleared |
| `0x239020`–`0x239033` | `particleTypes`, clamp to 16 |
| `0x23907e`–`0x239304` | per-particle loop, six formatted names over 16 slots |
| `0x239312`–`0x239350` | `explSound` 64-byte string, cached CRC of the sound name at `+0x994` |
| `0x239362`–`0x2393a8` | `damageRadius` `+0x998`, `damageValue(N)` `+0x99c`, `1.0f` at `+0x9a0` |
| `0x2393a0`–`0x23957a` | five normalised classes `+0x9a4`/`+0x9a8`/`+0x9b0`/`+0x9b4`/`+0x9b8` |
| `0x23958a`–`0x2395fd` | `kickRadius` `+0x9bc`, `kickOmega` `+0x9c0`, `kickVeloc` `+0x9c4` |
| `0x239602`–`0x23964b` | radius squares `+0x9c8`/`+0x9d0`, 4% bands `+0x9cc`/`+0x9d4` |
| `0x239653`–`0x239688` | `StartUpright` `+0x9e4`, `FriendlyFireDamage` `+0x9e0` |
| `0x23968d`–`0x2396e6` | `ChunkExplodeHeight` `+0x9d8` (≥0), `ChunkScrapValue` `+0x9dc` |
| `0x2396eb`–`0x239765` | `ChunkScrapClass1/2/3` `+0x9e8`/`+0x9ec`/`+0x9f0` |
| `0x23976f`–`0x239774` | `__EH_epilog3`, `ret 8` (true body end) |
| `0x2389ae`–`0x2389f4` | unattributed factory, `operator new(0x420)`, `FUN_01017e44`, vtable slot 1 |
| `0x2389f5`–`0x238a35` | unattributed factory, `operator new(0xa40)`, this body, vtable slot 10 |
| `0xcc425`–`0xcc43d` | `QuakeBlastClass` constructor calling this body |
| `0xcc451` | `QuakeBlastClass` vtable `0x118b780` → `. ?AVQuakeBlastClass@@` |
| `0x11c02ac` | `ExplosionClass` vtable (slots 1 = `0x010189ae`, 9 = `0x01019777`, 10 = `0x010189f5`) |
| `0x120cf30` | `ExplosionClass` complete object locator |
| `0x125a994` | `ExplosionClass` TypeDescriptor `. ?AVExplosionClass@@` |
| `0x11c01a8` | class label `explosion` |
| `0x11c01b4`–`0x11c020c` | six `particle*%d` format strings |
| `0x11c021c` | source path `e:\bigboat\bz2\source\fun3d\explosionclass.cpp` |
| `0x11fd04c` | float `0.0` (presence / clamp comparison) |
| `0x11fd138` | float `0.04` (4% falloff band) |
| `0x11a1ed0` | `sscanf("%f %f %f")` format used by the vector getter |
| `0x76b72084` | CRC-32 of `ExplosionClass`: the block scope passed in `EDX` |

## Regenerate

```
python evidence/deep/coverage/scout-capture.py --ticket T-89 --rva 0x238fbc --span 0x7bb
python tools/verify_crc_table.py
python tools/coverage_ledger.py
```
