> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xaf22a`
> Historical page: `MOVIE-RECORDING-SAVE-0xaf22a.md`
> Historical page SHA-256: `aa150a78adc17889dc5c64b2d27af94bd4c88c9312f0c8403f35dc0612beb6ef`
> Revision ticket: T-610

# Movie camera recording save at `0xaf22a`

`FUN_00e90e04` calls this body at `0xb11ea`, next to the clear at `0xb11ca`. It is the write side of
the 1,000-record camera table: it formats the same `data\movies\%s` path, opens it with mode `w`, and
writes the two three-float vectors of every record as text. The recorder's overflow path
[MOVIE-CAMERA-RECORDER-0xaf0ba.md](MOVIE-CAMERA-RECORDER-0xaf0ba.md) jumps here when its slot index
reaches 1,000, so an automatic recording ends by saving itself.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `d5c5a6c01fc84c34c50d3ba52eac571169debdbe5db8dbeb412d26d51aa1c809`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0xaf22a.txt` (52 lines),
census record at `evidence/deep/coverage/scout-t81-0xaf22a.json`.
Regenerate both with `python evidence/deep/coverage/scout-capture.py --ticket T-81 --rva 0xaf22a`.

<!-- procedure-contracts: 0xaf22a -->

## Contract

#### `0xaf22a` — save a camera recording (176 bytes)

Inventory name `FUN_00e8f22a`; 52 decoded instructions over 176 bytes (every byte decodes); five direct
calls, no indirect call, three string operands. The body takes no argument: the movie name is read from
the global 0x40-byte buffer `0xb6434e8`, which is what `PlayMovie` and the loader maintain. It aligns
the stack to eight bytes and checks the cookie from `0x123c034` through `__security_check_cookie` at
`0xaf2d1`.

**Path construction (`0xaf245`–`0xaf259`).** `sprintf_s(buffer, "data\\movies\\%s", 0xb6434e8)` fills
a 0x110-byte stack buffer; the format is the same literal at `0x1187260` the load path uses. The
wrapper `FUN_00ded95b` enforces its own 0x104 limit.

**Open (`0xaf25c`–`0xaf274`).** `fopen_s(&file, path, "w+")` is called through `[0x11338cc]` with the
mode literal at `0x1187270` (`w+`, not `w`). A non-zero error code selects the failure path. The
`FILE*` is stored at `[esp+4]`.

**Failure path (`0xaf278`–`0xaf28c`).** `FUN_00ff7b9b(1, "ERROR: SaveRecording to \"%s\" failed",
buffer)` is called; the format literal is at `0x118708c`. The table loop is skipped and the handle, if
any, is still closed at the exit.

**Table write (`0xaf28e`–`0xaf2b3`).** The loop starts at `0x1498750` (record zero's second vector) and
runs while the pointer is below `0x149f4b0`. Each iteration calls `FUN_00e90c44(file, record + 0)` and
`FUN_00e90c44(file, record + 0xc)`. That helper converts each float to a double and calls `fprintf`
(`0xdeda9c`) with the format `"%f \n"` at `0x1186fcc`, so every three-float vector becomes three text
lines and every 0x1c-byte record becomes six lines. All 1,000 records are written, including slots the
recorder never reached; those are whatever the clear or the last load left in the table.

**Close (`0xaf2b5`–`0xaf2c6`).** A non-null `FILE*` is passed to `fclose` (`[0x1133880]`).

**What the bytes do not settle.** `fprintf` failures are not checked: a full disk still reports
success. The write mode `w+` permits reading but no read is performed, so the choice is not explained
by this body. The file has no header, count or version field; its shape is six text lines per record by
construction. Whether saving empties or advances the table is decided by the caller, not here.

## Bound addresses

| VA | role |
|---|---|
| `0xaf22a`–`0xaf24f` | entry; global name `0xb6434e8`; stack cookie |
| `0xaf254` | `FUN_00ded95b` — `data\movies\%s` (`0x1187260`) |
| `0xaf26b` | `fopen_s(&file, path, "w+")` (`0x11338cc`, mode `0x1187270`) |
| `0xaf284` | `FUN_00ff7b9b` — `ERROR: SaveRecording to "%s" failed` (`0x118708c`) |
| `0xaf29a`, `0xaf2a5` | `FUN_00e90c44` — write one three-float vector |
| `0xaf2aa`–`0xaf2b3` | 1,000-record loop over `0x1498744`, stride `0x1c` |
| `0xaf2c0` | `fclose` (`0x1133880`) |
| `0xaf2d1` | `__security_check_cookie` (`0xe52e4c`) |

## Regenerate

```
python evidence/deep/coverage/scout-capture.py --ticket T-81 --rva 0xaf22a
python tools/coverage_ledger.py
```
