> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xaf0ba`
> Historical page: `MOVIE-CAMERA-RECORDER-0xaf0ba.md`
> Historical page SHA-256: `d17f979650e2ed846fa71c035b73052090e06f0a47b1d193f2ff16c00b459b27`
> Revision ticket: T-610

# Movie camera recording sampler at `0xaf0ba`

The [coverage ledger](COVERAGE.md) lists this body in the gap without a module binding or a string, so
its identity comes from its call graph and its data. `FUN_00e90cd5` — the movie-manager command path
that also calls `PlayMovie` and `PlayMove` — calls it at `0xb0d44`, and it writes the same
1000-record camera table that `FUN_00e8f2da` clears and `FUN_00e8f17b`/`FUN_00e8f22a` load and save.
It is the recording side of the movie subsystem: it converts elapsed engine time into a table slot and
stores the live camera's two three-float vectors there once per slot.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `66b595a27ec76a86a861455d66451d6238984e19defcf1e8419bdc84eac8e28f`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0xaf0ba.txt` (41 lines),
census record at `evidence/deep/coverage/scout-t79-0xaf0ba.json`.
Regenerate both with `python evidence/deep/coverage/scout-capture.py --ticket T-79 --rva 0xaf0ba`.

<!-- procedure-contracts: 0xaf0ba -->

## Contract

#### `0xaf0ba` — movie camera recording sampler (193 bytes)

Inventory name `FUN_00e8f0ba`; body SHA-256 is recorded in the census; 41 decoded instructions over
193 bytes (every byte decodes, no undecoded remainder); one direct call, no indirect call, no string
operand, four image-address immediates. Direct caller `FUN_00e90cd5` (site `0xb0d44`); no stack
argument and a bare `ret` at `0xe8f165`, so the body takes no parameters. The tail at `0xe8f176` is a
`jmp 0xe8f22a`, which is the recording-save procedure and not a return.

**Slot arithmetic (`0xe8f0ba`–`0xe8f0e9`).** `ECX` is loaded from the engine singleton `0x12a8e18`;
`[ecx + 0x68]` minus the global `0x186852c` is multiplied by ten and divided by `[ecx + 0xc4]`
(`idiv`, `0xe8f0d5`). The quotient is the slot index and is stored to `0x1868bac` before use. The
previous index is read into `EDI` at `0xe8f0c2`, so the comparison at `0xe8f0eb` is "same slot as last
time", not "same slot as the table head". A quotient of 1000 or more transfers to the save path:
`0x1868bac` is zeroed, the byte at `0x186ac4c` is cleared, and control jumps to the save procedure
`0xe8f22a` (`0xe8f166`–`0xe8f176`).

**Sampling (`0xe8f0ef`–`0xe8f164`).** When the slot is new, `GetCameraPosition(0x1498314,
0x149871c)` fills two three-float vectors. The record address is `index * 0x1c + 0x1498744`; the first
vector is copied to slot `+0` (`0xe8f10b`–`0xe8f12b`) and the second to slot `+0xc`
(`0xe8f133`–`0xe8f15b`). The six stores are the complete write: the four remaining bytes of the
0x1c-byte record are untouched here.

**Table bounds.** The table base is `0x1498744`, the stride is `0x1c`, and the clear loop in
`FUN_00e8f2da` runs to `0x149f4a8`, which is 1,000 records. The index test at `0xe8f0e3` agrees: a
quotient of 1000 ends the recording instead of writing past the table. `GetCameraPosition` itself is
documented in [CORE-CAMERA.md](CORE-CAMERA.md): it copies two vectors from the camera object fields
`+0x80` and `+0x70`.

**What the bytes do not settle.** `[0x12a8e18] + 0x68` and `+0xc4` are read as time and a divisor by
arithmetic role only; the body names neither unit. The setter of `0x186852c` is outside this body, so
whether it is a recording start time or a segment origin is not established here. The two sampled
vectors are position and a second three-float camera vector; [CORE-CAMERA.md](CORE-CAMERA.md) records
the same split without naming the second vector's role. The byte at `0x186ac4c` is cleared when the
table overflows but is not read in this body, so its meaning is unresolved. The tail call means the
save procedure inherits this frame's return address.

## Bound addresses

| VA | role |
|---|---|
| `0xe8f0ba`–`0xe8f0c2` | engine singleton `0x12a8e18`, previous slot `0x1868bac` |
| `0xe8f0cb`–`0xe8f0d5` | `(engine+0x68 - 0x186852c) * 10 / engine+0xc4` |
| `0xe8f0dd`–`0xe8f0ed` | store slot; `>= 1000` or unchanged-slot gates |
| `0xe8f0f9` | `GetCameraPosition(0x1498314, 0x149871c)` |
| `0xe8f106`–`0xe8f15b` | write six floats to `0x1498744 + index*0x1c` |
| `0xe8f166`–`0xe8f176` | overflow: clear slot and `0x186ac4c`, tail-call `0xe8f22a` |
| `0x1498744`–`0x149f4a3` | 1,000 camera records, stride `0x1c` |

## Regenerate

```
python evidence/deep/coverage/scout-capture.py --ticket T-79 --rva 0xaf0ba
python tools/coverage_ledger.py
```
