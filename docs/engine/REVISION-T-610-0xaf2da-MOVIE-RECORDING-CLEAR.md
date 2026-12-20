> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xaf2da`
> Historical page: `MOVIE-RECORDING-CLEAR-0xaf2da.md`
> Historical page SHA-256: `5165ea209c5e8b8e2068c3f1129c327227da679a121cd200ea17dd32072c67fe`
> Revision ticket: T-610

# Movie camera recording clear at `0xaf2da`

`FUN_00e90e04` calls this body at `0xb11ca`, immediately before the recording save at `0xb11ea`. It is
the smallest member of the movie camera recording family: it zeroes the six floats of every record in
the 1,000-record table at `0x1498744`, leaving the fourth dword of each 0x1c-byte stride untouched.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `d687aadfe57f295cddfb7ad93e7c11bccb1f10959fe06e87ba864feae46b4df7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0xaf2da.txt` (11 lines),
census record at `evidence/deep/coverage/scout-t82-0xaf2da.json`.
Regenerate both with `python evidence/deep/coverage/scout-capture.py --ticket T-82 --rva 0xaf2da`.

<!-- procedure-contracts: 0xaf2da -->

## Contract

#### `0xaf2da` — clear the camera recording table (39 bytes)

Inventory name `FUN_00e8f2da`; 11 decoded instructions over 39 bytes (every byte decodes); no call, no
string operand, one image-address immediate, one return. The body takes no argument and uses no stack
frame; it returns with the bare `ret` at `0xe8f300`.

**Loop (`0xe8f2da`–`0xe8f2fe`).** `EAX` is loaded with `0x1498748`, the second dword of record zero
(record base `0x1498744`). Each iteration clears six dwords at `[eax-4]`, `[eax]`, `[eax+4]`,
`[eax+8]`, `[eax+0xc]` and `[eax+0x10]` — that is record offsets `0` through `0x14`, the two
three-float camera vectors. `EAX` then advances by the record stride `0x1c` and the loop continues
while it is below `0x149f4a8`. That bound is 1,000 iterations, so every record is cleared.

**What is not cleared.** The last four bytes of each 0x1c-byte record, offsets `0x18`–`0x1b`, are not
touched by this body. The recorder at
[MOVIE-CAMERA-RECORDER-0xaf0ba.md](MOVIE-CAMERA-RECORDER-0xaf0ba.md) writes only the six floats, and
the save at [MOVIE-RECORDING-SAVE-0xaf22a.md](MOVIE-RECORDING-SAVE-0xaf22a.md) also writes only those
six, so the purpose of the spare dword is not established here. No caller returns a value from this
body.

## Bound addresses

| VA | role |
|---|---|
| `0xe8f2da`–`0xe8f2e6` | record zero base `0x1498744`, offsets `0`–`0x14` |
| `0xe8f2ea`–`0xe8f2f2` | remaining three clears, offsets `0xc`–`0x14` |
| `0xe8f2f6`–`0xe8f2fe` | stride `0x1c`, bound `0x149f4a8` (1,000 records) |
| `0xe8f300` | `ret` |

## Regenerate

```
python evidence/deep/coverage/scout-capture.py --ticket T-82 --rva 0xaf2da
python tools/coverage_ledger.py
```
