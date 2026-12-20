> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xb01fe`
> Historical page: `MOVIE-PLAYMOVIE-0xb01fe.md`
> Historical page SHA-256: `922c3ae2de154e6169ec046c0c3be3a93de19bb67a90ed33315270c3fb9818ed`
> Revision ticket: T-610

# Movie playback entry `PlayMovie` at `0xb01fe`

`PlayMovie` is one of the two exported movie entry points (`PlayMove` is the other). Its caller is the
movie-manager command path `FUN_00e90cd5`, and its only direct callees are `FUN_00e90772` (the movie
list loader), `FUN_00e9033f` (the id-to-index lookup), `FUN_00ef4347` (the camera reset) and
`FUN_00e8f338` (the camera transition tick documented at
[MOVIE-CAMERA-TRANSITION-0xaf338.md](MOVIE-CAMERA-TRANSITION-0xaf338.md)). The body selects a named
movie from a small table, advances one entry per call, and starts the camera transition for the
selected record.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `4ff0309ad54c4be29e1efa18a3c71721d670bf50312ff85d88df07b401c40681`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0xb01fe.txt` (77 lines),
census record at `evidence/deep/coverage/scout-t83-0xb01fe.json`.
Regenerate both with `python evidence/deep/coverage/scout-capture.py --ticket T-83 --rva 0xb01fe`.

<!-- procedure-contracts: 0xb01fe -->

## Contract

#### `0xb01fe` — `PlayMovie(char name[64])` (254 bytes)

Inventory name `PlayMovie`; 77 decoded instructions over 254 bytes (every byte decodes); four direct
calls, no indirect call, no string operand in the body but five image-address literals. Stack
convention: one argument at `[ebp+8]`, a 0x40-byte name buffer; returns a byte in `AL` and a bare
`ret` at `0xe902fb`.

**Name aliasing (`0xe90210`–`0xe90231`).** The first four bytes of the argument are compared with the
literal `***` at `0x118725c`. On a match the body calls `strncpy_s(name, 0x40, 0xb643468, -1)`
(import thunk `[0x1133958]`) to restore the previous movie name into the caller's buffer. The name is
therefore an in/out buffer: `***` means "the one that was played last".

**New movie path (`0xe90234`–`0xe90276`).** `strncmp(0xb643428, name, 0x40)` (import
`[0x113390c]`) compares the requested name with the stored current name. When they differ, 16 dwords
are copied into `0xb643428`, `FUN_00e90772` is called with the name, the current id `0x18619fc` is set
to `-1`, the phase byte `0x186004d` and tick counter `0x186206c` are cleared, the advance flag
`0x186004e` is set to `1`, and the body returns `1`. `FUN_00e90772` is the only body that fills the
movie table; its wide path format `L"%s\\movies\\%s"` and its `script.create.cinfile` /
`script.load.cinfile` literals are the observed evidence that this is a script-list load, not a
complete contract for the loader.

**Same movie, advance requested (`0xe90278`–`0xe902da`).** With `0x186004e` set, the current id is
incremented and stored, `FUN_00e9033f()` is called to resolve that id to a table index, the result is
stored at `0x186a60c`, and the advance flag is cleared. When the returned index is `1000` (the
lookup's not-found sentinel) the body calls `FUN_00ef4347` and returns `0`. Otherwise it reads the
flag byte at `0x1498320 + (id + 1)*0x154 + 0xd0` and requires it non-zero, and compares `1e-4`
(`0x11fd0a0`) with the duration at `0x1498320 + index*0x154 + 8`; only a duration above the threshold
starts `FUN_00e8f338` on the record and returns `1`. Note that the flag read uses the incremented id
while the duration read uses the resolved index; the two agree only while ids are contiguous.

**Same movie, no advance (`0xe902dc`–`0xe902f3`).** The current scene index from `0x186a60c` selects
the record at `0x1498320 + index*0x154`, `FUN_00e8f338` is called on it, and the body returns `1`.
This is the replay path: it re-enters the current transition without touching the movie table.

**Movie table shape.** `FUN_00e9033f` scans from `0x1498430` (record `+0x110`, the id field) in
0x154-byte strides and stops at `0x149882c`, which is three records. The table therefore holds three
movie entries; `0x3e8`/`1000` is the not-found return, not a table index. The record layout observed
here is id at `+0x110`, duration at `+8`, and a flag byte at `+0xd0`.

**What the bytes do not settle.** The movie name is not validated beyond the 0x40-byte buffer, and the
body does not check the loader's success: `FUN_00e90772` returns no value the caller tests. The flag at
`+0xd0` and the duration at `+8` are read by role, not by a named structure. Whether the three table
records are a movie list, a scene list or a mixed list is not named anywhere in this body; the loader
`FUN_00e90772` and the movie-manager caller hold that contract. The `***` literal is a sentinel by
comparison, not an established command string.

## Bound addresses

| VA | role |
|---|---|
| `0xe901fe` | entry (`[ebp+8]` = 0x40-byte name buffer) |
| `0xe90212`–`0xe9022a` | `***` comparison (`0x118725c`) and `strncpy_s` restore |
| `0xe90234`–`0xe90248` | `strncmp(0xb643428, name, 0x40)` |
| `0xe9024f`–`0xe90270` | copy name, set id `-1`, clear phase/tick, set advance |
| `0xe90253` | `FUN_00e90772` — movie list loader |
| `0xe90290` | `FUN_00e9033f` — id to index |
| `0xe902a4`–`0xe902d1` | not-found, flag and duration gates |
| `0xe902d3` | `FUN_00ef4347` — camera reset |
| `0xe902ee`, `0xe9032d` | `FUN_00e8f338` — camera transition |
| `0x1498320`–`0x149882b` | three 0x154-byte movie records |
| `0x18619fc`, `0x186a60c`, `0x186004e` | current id, current index, advance flag |
| `0x186004d`, `0x186206c` | playback phase and tick counter |
| `0xb643428`, `0xb643468` | current and previous 0x40-byte movie names |

## Regenerate

```
python evidence/deep/coverage/scout-capture.py --ticket T-83 --rva 0xb01fe
python tools/coverage_ledger.py
```
