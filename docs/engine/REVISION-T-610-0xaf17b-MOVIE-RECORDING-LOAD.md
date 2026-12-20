> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xaf17b`
> Historical page: `MOVIE-RECORDING-LOAD-0xaf17b.md`
> Historical page SHA-256: `5942f5d70f23427d3d85896f40caa5ca08b39a08d7f97fc7078b5b2c7bdbc8a2`
> Revision ticket: T-610

# Movie camera recording load at `0xaf17b`

`PlayRecording` calls this body at two sites (`0xaed0e`, `0xaeef4`), and its literal strings name the
format it reads: `data\movies\%s`, mode `r`, and the failure text `ERROR: LoadRecording from "%s"
failed`. It fills the 1,000-record camera table at `0x1498744` that
[MOVIE-CAMERA-RECORDER-0xaf0ba.md](MOVIE-CAMERA-RECORDER-0xaf0ba.md) samples and
[MOVIE-RECORDING-CLEAR-0xaf2da.md](MOVIE-RECORDING-CLEAR-0xaf2da.md) clears.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `7b53fdb366ce1fcb6153bfb2c0fb1a82391959b025fb216bbe1dcc5e595b1e8a`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0xaf17b.txt` (50 lines),
census record at `evidence/deep/coverage/scout-t80-0xaf17b.json`.
Regenerate both with `python evidence/deep/coverage/scout-capture.py --ticket T-80 --rva 0xaf17b`.

<!-- procedure-contracts: 0xaf17b -->

## Contract

#### `0xaf17b` — load a camera recording (175 bytes)

Inventory name `FUN_00e8f17b`; 50 decoded instructions over 175 bytes (every byte decodes); five
direct calls over five distinct targets, no indirect call, three string operands. Fastcall: the movie
name arrives in `ECX` and is consumed as the third `sprintf_s` argument (`0xaf18f`); there is no stack
argument. The body builds a frame, installs the stack cookie from `0x123c034` and returns through
`__security_check_cookie` at `0xaf223`.

**Path construction (`0xaf190`–`0xaf1a1`).** A 0x110-byte stack buffer receives
`sprintf_s(buffer, "data\\movies\\%s", name)`; the format literal is at `0x1187260`. The wrapper
`FUN_00ded95b` supplies its own 0x104 limit and forwards to the CRT formatted-output routine.

**Open (`0xaf1a4`–`0xaf1c2`).** `fopen_s(&file, buffer, "r")` is called through `[0x11338cc]` with the
mode literal at `0x1187414`. Unlike the C `fopen` pointer convention, the import returns an error code:
a non-zero result is the failure path. The `FILE*` lands at `[ebp-0x114]`.

**Failure path (`0xaf1c4`–`0xaf1da`).** The body calls the logger `FUN_00ff7b9b(1,
"ERROR: LoadRecording from \"%s\" failed", buffer)` and skips the table read. The logger's own format
`"%s\n"` and severity byte are visible at `0xff7b9b`; nothing here retries or falls back to an empty
recording.

**Table read (`0xaf1dc`–`0xaf207`).** The loop starts at `0x1498750`, which is the second vector of
record zero (`0x1498744 + 0xc`), and runs while the pointer is below `0x149f4b0`. Each iteration calls
`FUN_00e90bb6(file, record + 0)` and `FUN_00e90bb6(file, record + 0xc)`, so it reads two three-float
vectors per 0x1c-byte record and covers 1,000 records. `FUN_00e90bb6` reads three text values into a
0x80-byte buffer and converts them with the CRT float parser `[0x11336fc]`; it does not test for
end-of-file, so a truncated file leaves the remaining slots at whatever the caller last stored.

**Close (`0xaf207`–`0xaf21c`).** When the `FILE*` is non-null the body calls `fclose`
(`[0x1133880]`) and then returns. A null handle after a successful open is not possible, but the guard
is present and is kept.

**What the bytes do not settle.** The name is trusted as-is: there is no validation beyond the
`sprintf_s` limit, and no directory creation. The file is read as text; the exact number of tokens per
vector is fixed by `FUN_00e90bb6`'s three conversions, not by a header or a count. Which of the two
vectors is the camera position and which the second camera vector is inherited from
`GetCameraPosition` in [CORE-CAMERA.md](CORE-CAMERA.md), not established here.

## Bound addresses

| VA | role |
|---|---|
| `0xaf17b`–`0xaf196` | entry; name in `ECX`; `sprintf_s` buffer and format `0x1187260` |
| `0xaf19c` | `FUN_00ded95b` — formatted write into the path buffer |
| `0xaf1b7` | `fopen_s(&file, path, "r")` (`0x11338cc`, mode `0x1187414`) |
| `0xaf1d2` | `FUN_00ff7b9b` — `ERROR: LoadRecording from "%s" failed` (`0x1187418`) |
| `0xaf1ea`, `0xaf1f7` | `FUN_00e90bb6` — read one three-float vector |
| `0xaf1fc`–`0xaf205` | 1,000-record loop over `0x1498744`, stride `0x1c` |
| `0xaf216` | `fclose` (`0x1133880`) |
| `0xaf223` | `__security_check_cookie` (`0xe52e4c`) |

## Regenerate

```
python evidence/deep/coverage/scout-capture.py --ticket T-80 --rva 0xaf17b
python tools/coverage_ledger.py
```
