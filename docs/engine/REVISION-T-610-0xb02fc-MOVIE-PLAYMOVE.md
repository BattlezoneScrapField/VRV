> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xb02fc`
> Historical page: `MOVIE-PLAYMOVE-0xb02fc.md`
> Historical page SHA-256: `1101ff78d28fa33c017fa393846a68f2a8e86774a2b2c1686f3193ec1c43ea9d`
> Revision ticket: T-610

# Movie continue entry `PlayMove` at `0xb02fc`

`PlayMove` is the small companion to `PlayMovie`: `FUN_00e90cd5` — the same movie-manager command path
that calls `PlayMovie` — calls it at `0xb0cf2`. It does not select or load a movie; it ticks the camera
transition of the scene that is already current, and refuses while an advance to the next scene is
still pending. Its only direct callee is `FUN_00e8f338`, the transition tick documented at
[MOVIE-CAMERA-TRANSITION-0xaf338.md](MOVIE-CAMERA-TRANSITION-0xaf338.md).

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `7e2b3d581b752c2f3aac7baab99327787344a472be5a39413a3faaa31665ae34`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0xb02fc.txt` (14 lines),
census record at `evidence/deep/coverage/scout-t84-0xb02fc.json`.
Regenerate both with `python evidence/deep/coverage/scout-capture.py --ticket T-84 --rva 0xb02fc`.

<!-- procedure-contracts: 0xb02fc -->

## Contract

#### `0xb02fc` — `PlayMove()` (67 bytes)

Inventory name `PlayMove`; 14 decoded instructions over 67 bytes (every byte decodes); one direct call,
no indirect call, no string operand, three image-address literals, two returns. No argument is read and
no stack frame is built: the body tests globals and returns a byte in `AL`.

**Advance guard (`0xe902fc`–`0xe90303`).** When `0x186004e` is non-zero — the same "advance to the next
scene" flag that `PlayMovie` sets when it loads a movie — the body clears it and returns `0`. A
`PlayMove` issued at that moment is therefore consumed without ticking anything, which keeps the
next-scene request from being overwritten by a continue request in the same command frame.

**Tick clamp (`0xe90305`–`0xe90316`).** Otherwise the body compares the constant `1.0`
(`0x11fd27c`) with the tick counter at `0x186206c`. When the counter is lower than `1.0` it is zeroed;
when it is already at or above `1.0` it is left alone. Since `FUN_00e8f338` advances that counter by
exactly `1.0` per completed tick, the effect is "a counter below one tick is treated as not started".
The constant is a float `1.0`, not an epsilon.

**Tick (`0xe9031d`–`0xe90334`).** The current scene index `0x186a60c` is scaled by the record stride
`0x154` and added to the table base `0x1498320`; that record pointer is passed to `FUN_00e8f338` in
`ECX`, and the body returns `1`. The same table and stride are used by `PlayMovie` and by the id
lookup `FUN_00e9033f`.

**What the bytes do not settle.** The body does not verify that `0x186a60c` was ever set; a zeroed
index would tick the first table record. Whether `PlayMove` is a per-frame tick or a one-shot command
is decided by `FUN_00e90cd5`, not here. The meaning of a `0` return is not named: the body has already
consumed the advance flag on that path.

## Bound addresses

| VA | role |
|---|---|
| `0xe902fc`–`0xe90303` | advance flag `0x186004e`; clear and return `0` |
| `0xe90305`–`0xe90316` | `1.0` (`0x11fd27c`) vs tick counter `0x186206c` |
| `0xe9031d`–`0xe9032d` | record `0x1498320 + 0x186a60c * 0x154` |
| `0xe9032d` | `FUN_00e8f338` — camera transition tick |
| `0xe90332` | return `1` |

## Regenerate

```
python evidence/deep/coverage/scout-capture.py --ticket T-84 --rva 0xb02fc
python tools/coverage_ledger.py
```
