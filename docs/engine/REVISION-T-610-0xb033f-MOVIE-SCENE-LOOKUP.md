> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xb033f`
> Historical page: `MOVIE-SCENE-LOOKUP-0xb033f.md`
> Historical page SHA-256: `c777fd3a3265ffda8a552174b90b209dd4151c7b158ec2dfff48eb3c696f206b`
> Revision ticket: T-610

# Movie id to record index at `0xb033f`

`PlayMovie` calls this body at `0xb0290` after incrementing the current movie id. It is the resolver
between the integer id kept at `0x18619fc` and the index of the record that carries that id in the
movie table at `0x1498320`. Its return value is the index used by the camera transition; `1000` is the
not-found sentinel.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `ef9f160e5f7abe761e639a6427b12b18a625c19e3cf0fed7485da8a1c6935e24`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0xb033f.txt` (13 lines),
census record at `evidence/deep/coverage/scout-t85-0xb033f.json`.
Regenerate both with `python evidence/deep/coverage/scout-capture.py --ticket T-85 --rva 0xb033f`.

<!-- procedure-contracts: 0xb033f -->

## Contract

#### `0xb033f` — find the record index for the current movie id (39 bytes)

Inventory name `FUN_00e9033f`; 13 decoded instructions over 39 bytes (every byte decodes); no call, no
string operand, two image-address immediates, two returns. No argument is read: the id is taken from
the global `0x18619fc`, and the body returns an integer in `EAX`.

**Scan (`0xe9033f`–`0xe9035b`).** `EDX` receives the current id, `ECX` is zeroed, and `EAX` starts at
`0x1498430`, which is `0x1498320 + 0x110` — the id field of record zero. Each comparison tests
`[eax] == edx`; a match returns the current `ECX`. A miss advances `EAX` by the record stride `0x154`
and increments `ECX`, while `EAX` stays below `0x149882c`. That bound is exactly three strides from
`0x1498430`, so the table searched here holds three records.

**Not found (`0xe9035d`–`0xe90365`).** When the scan exhausts the three records the body returns
`1000` (`0x3e8`). `PlayMovie` compares the result with the same constant, which is what makes the
value a sentinel rather than an index; no record can return it because the loop cannot reach index
three.

**What the bytes do not settle.** Ids are assumed unique; a duplicate id would return the first record.
The table size is measured from this loop bound, not from a named count, and the three-record bound is
consistent with the table extent used by `PlayMovie` but is not independently declared anywhere. The
body does not validate the id, so a negative id simply fails to match and returns `1000`.

## Bound addresses

| VA | role |
|---|---|
| `0xe9033f`–`0xe90347` | id `0x18619fc`; index `0`; first id field `0x1498430` |
| `0xe9034c`–`0xe90356` | compare and stride `0x154`, bound `0x149882c` |
| `0xe9035d` | not-found return `1000` |
| `0xe90363` | matched index return |

## Regenerate

```
python evidence/deep/coverage/scout-capture.py --ticket T-85 --rva 0xb033f
python tools/coverage_ledger.py
```
