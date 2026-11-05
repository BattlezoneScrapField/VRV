# Cineractive tools: the eight-body command family at `0xaf9dc`–`0xb0e04`

This page contracts eight recorded bodies that form one code family: the shell's
cineractive move editor and camera-recording command path. They share the
`MoveManager`, `CinCamDolly` and `RecordManager` controls, the `script.*` variable
namespace, the `CameraActions` array at `0x14983f0`, and each other through direct
calls. The family was selected from the seed `0xaf9dc`, not from a relevance list.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Image base `0xde0000`; all addresses are RVAs. Each body decodes completely and
ends in a return; no body was executed. Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x<rva>.txt`, with census records
`scout-t87-0x<rva>.json`.

The labels below are descriptive roles. A historical public sample,
`corpus/github/Nielk1__BZ2-LuaMission/.../Missions/Shared/cintools.cpp`, contains
the same call order and the same literal names; it corroborates the reading but
is not the 2.0.185 source and does not establish symbol identity. The bytes are
the authority for every address and field offset on this page.

<!-- procedure-contracts: 0xaf9dc 0xafb95 0xafe46 0xafea4 0xb042f 0xb062d 0xb0cd5 0xb0e04 -->

## Family map

| RVA | body | bytes / insns | role label | source analogue |
|---|---|---|---|---|
| `0xaf9dc` | `FUN_00e8f9dc` | 441 / 116 | one-time cineractive command and variable registration | `cinToolSetup` |
| `0xafb95` | `FUN_00e8fb95` | 689 / 177 | create-or-reset the move editor's variables | `EditSetup` |
| `0xafe46` | `FUN_00e8fe46` | 94 / 34 | read three sequence ordinals, then save the camera-action array | `SaveSequence` |
| `0xafea4` | `FUN_00e8fea4` | 298 / 62 | capture thirteen editor floats and three strings into a camera action | `SaveMove` |
| `0xb042f` | `FUN_00e9042f` | 510 / 112 | load a named camera action into the dolly editor | `LoadCinMove` |
| `0xb062d` | `FUN_00e9062d` | 74 / 23 | open the dolly editor and choose the first empty action slot | `AddCinMove` |
| `0xb0cd5` | `FUN_00e90cd5` | 303 / 97 | per-tick move, movie, recording and vehicle playback pump | no single source body |
| `0xb0e04` | `FUN_00e90e04` | 1,175 / 291 | command dispatcher for the cineractive and recording controls | `CinProcessCommand` plus handlers |

The direct-call edges bind the family: `0xb0cd5` calls `0xaf9dc`; `0xb042f`
and `0xb062d` call `0xafb95`; `0xb0e04` calls `0xb042f`, `0xb062d`, `0xafe46`
and `0xafea4`; and `0xafe46` calls the array-save body `0xaf`-family member
`0xe8ffce`. The shared array base is `0x14983f0` in `0xb042f`, `0xb062d` and
`0xb0e04`, and the stride is `0x154`.

## `0xaf9dc` — one-time cineractive registration

The body tests `[0x1867e6d]` at `0xe8f9ef`; when it is already one, control
jumps directly to the final `IFace_Activate("MoveManager")` at `0xe8fb7b`.
On the first call it performs thirteen `IFace_CreateCommand` calls
(`0xe8fa04`–`0xe8fa94`) with the literal names `script.create.cinfile`,
`script.load.cinfile`, `script.load.move`, `script.add.move`,
`script.run.sequence`, `script.load.sequencer`, `script.setStart.values`,
`script.setEnd.values`, `script.setDuration.values`, `script.test`,
`script.save`, `script.back.set` and `script.sound`.

It then creates the string variables `script.newcin.name` and
`script.cinfiles.name`, each set to the empty string at `0x1185e00`. The loop at
`0xe8fad9`–`0xe8fb3f` runs ten times, formats `script.n%d.name` and
`script.n%d.value`, creates one string and one float variable per index, and
writes `3` and the float `15.0` (`0x41700000`) into the new float record's
metadata fields. Finally it passes three configuration names through helper
`FUN_00efded8` and calls `IFace_Exec` for each at `0xe8fb4c`, `0xe8fb5d` and
`0xe8fb6e`: `bzshell_cam_move`, `bzshell_cin_cam_dolly` and
`bzshell_sequence_edit`. The done byte is set at `0xe8fb74`, and
`IFace_Activate("MoveManager")` runs on both paths.

This is a registration side effect, not a per-frame path. The two string
variables and the ten indexed pairs are created once; a second call does not
duplicate them.

## `0xafb95` — create or reset the move-editor variables

`[0x1867e6c]` selects one of two branches. When it is zero, the body creates the
thirteen float variables `script.xPos.value`, `yPos`, `zPos`, `xDir`, `yDir`,
`zDir`, `xPosEnd`, `yPosEnd`, `zPosEnd`, `xDirEnd`, `yDirEnd`, `zDirEnd` and
`script.velocity.value`, then creates `script.name.data` and
`script.play.sound` as empty strings. The creation helper is `0x11131c6`; the
string setter is `0x1113fbb`.

When the byte is one, the body instead writes zero through `IFace_SetFloat` for
the same thirteen names and empty strings through `IFace_SetString` for
`script.name.data`, `script.play.sound` and `editor.object.label`. It sets
`[0x1867e6c]` to one after the creating branch. Every write is a reset to zero
or the empty string; no value is read from a camera or a file.

The literal set matches `EditSetup` in the historical sample, including the
three strings. The binary's two-branch structure explains why the same body has
both `0x11131c6` creation calls and `IFace_SetFloat`/`IFace_SetString` calls.

## `0xafe46` — save three sequence ordinals

The loop starts at `0x1498430` and stops at `0x149882c` (`0xe8fe89`), with a
stride of `0x154`: exactly three `CameraActions` records in this build. For each
index it formats `script.n%d.value` into a stack buffer
(`FUN_00dec1e0`), reads the float through `IFace_GetFloat`, converts it to an
integer through `FUN_01119110`, and stores the integer at the start of the
record. After the third record it calls `FUN_00e8ffce` at `0xe8fe91`, the
560-byte array-saving body.

The body takes no arguments and returns with `ret` at `0xe8fea3`. The three
records are the sequence prefix of the same array that `0xb042f` and `0xb062d`
walk; the loop bound is measured, not inherited from the ten-entry historical
sample.

## `0xafea4` — capture the editor controls into a camera action

The body receives the destination record in `ECX` (`mov esi, ecx` at
`0xe8feaa`). It reads thirteen floats through `IFace_GetFloat` and stores them
at `+0xa0`, `+0xa4`, `+0xa8`, `+0xac`, `+0xb0`, `+0xb4`, `+0xb8`, `+0xbc`,
`+0xc0`, `+0xc4`, `+0xc8`, `+0xcc` and `+0x8`. The first twelve are the start
and end position/direction components; the thirteenth, `script.velocity.value`,
is written to `+0x8`.

It then reads three strings with `IFace_GetString` and a size limit of `0x27`
(39 bytes): `script.name.data` to `+0xd0`, `editor.object.label` to `+0x4c`,
and `script.play.sound` to `+0x114`. There are no conditional jumps and no
writes outside the destination object. The field offsets and the 39-byte
bounds are read directly from the stores and pushes at `0xe8ff8a`–`0xe8ffc9`.

## `0xb042f` — load a named camera action

The body begins by calling `0xafb95` (the reset body), then deactivates
`MoveManager` and activates `CinCamDolly` at `0xe9043e`–`0xe9044f`. It walks
the three records at `0x14983f0`, stride `0x154`, and compares the
caller-supplied name in `[ebp - 4]` with the record's first byte string. On a
match it writes twelve floats from record offsets `0x14983c0`–`0x14983ec` and
the velocity from `0x1498328` through `IFace_SetFloat`, then three strings from
the record through `IFace_SetString` at `0xe905e5`–`0xe9060d`.

The matched index is stored to `0x186a60c` at `0xe90615`. The loop then sets
`esi` to `0x1f`, so the comparison at `0xe9061f` ends it. If no record matches,
the body still returns after walking all three; it does not clear the editor a
second time.

## `0xb062d` — open the dolly editor for a new action

The first byte of the global series name at `0xb643468` is the guard. When it
is zero, the body returns immediately at `0xe90675`. Otherwise it calls
`0xafb95`, deactivates `MoveManager`, activates `CinCamDolly`, and scans the
three records at `0x14983f0` for the first record whose first byte is zero. It
stores that index to `0x186a60c` and stops.

The body does not clear the record, allocate a slot, or write a name. It only
selects the first empty slot after switching screens. The measured three-record
bound is the same bound used by `0xafe46` and `0xb042f`.

## `0xb0cd5` — per-tick movie and recording pump

This body is reached from `FUN_00e8018c` at `0xa04e4`. It gates five global
state bytes in sequence:

| site | state byte | action |
|---|---|---|
| `0xe90cea` | `0x1867e6e` | call `0xe902fc`; if it returns zero, call `CameraFinish` |
| `0xe90d05` | `0x1867e6f` | call `0xe901fe`; if it returns zero, call `CameraFinish` |
| `0xe90d3c` | `0x186ac4c` | call the recording sampler `0xe8f0ba` |
| `0xe90d49` | `0x186ac4d` | call `0xe8eede`, store its result in the same byte |
| `0xe90d6b` | `0x186ac4f` | call `0xe8e9c4` |
| `0xe90d78` | `0x186ac4e` | call `0xe8e928` and store its result in the same byte |

After those state machines it reads `script.cin.edit` and
`script.record.edit`. A nonzero `script.cin.edit` calls `0xaf9dc` (the one-time
registration body) and writes zero back; a nonzero `script.record.edit`
activates `RecordManager` and writes zero back. The final stores at
`0xe90db8` and `0xe90def` make those edit triggers one-shot.

The two playback branches (`0xe902fc` and `0xe901fe`) are the move and movie
steppers that call `CameraFinish` when they report completion. The three
recording/vehicle branches are separate state bytes; this body does not merge
them into one flag.

## `0xb0e04` — command dispatcher

The body receives a 32-bit event/command value in `ESI`. Two literal constants
are handled before the hash table: `0xda5f5ce6` calls `CameraReady` and sets
`[0x1867e6e]`, and `0xd29338f` calls `CameraReady` and sets `[0x1867e6f]`
(`0xe90e1c`–`0xe90e3d`). These are the two preview-state bytes read by
`0xb0cd5`.

The dispatcher then computes nineteen string hashes through `FUN_0110dd81`,
each as `(0, literal)`, and compares the incoming `ESI` with each result. The
literal table covers the thirteen cineractive commands from `0xaf9dc` and the
record/vehicle commands `script.record.name`, `script.start.record`,
`script.stop.record`, `script.play.record`, `script.start.vehicle`,
`script.stop.vehicle` and `script.play.vehicle`.

The branch bodies establish the handled operations. The start/end branches call
`GetCameraPosition` twice and write six floats each (`0xe90f8d`–`0xe910bf`);
the move-load branch calls `0xb042f` at `0xe9114f`; the add-move branch calls
`0xb062d` at `0xe91159`; the run-sequence branch calls `0xafe46` at
`0xe9116d`; the test, save and sound branches call `0xafea4` at `0xe910e8`,
`0xe910fe` and `0xe91195`. The list-load branch calls
`IFace_GetSelectedItem("MoveManager.MoveList.List", ...)` at `0xe91144` before
dispatching. The remaining calls to `0xb0677`, `0xb0366`, `0xaffce`, `0xaf2da`,
`0xaf22a` and `0xaebc2` are the sequence, file and recording handlers reached
from their own branches.

The body reads four strings through `IFace_GetString` and writes through
`IFace_SetFloat` twelve times. It has one return at `0xe9129a`; the dispatch is
a comparison chain, not an indirect jump table.

## What the bytes do not settle

- The historical sample names the functions and explains the intended
  workflow, but it is a different build. The binary's three-record array and
  ten-entry variable loop are measured here; the sample's thirty-record and
  ten-entry constants are not copied into this contract.
- The 32-bit constants at `0xe90e1c` and `0xe90e30` are compared but not
  resolved to command names on this page. They set the same two preview bytes
  that `0xb0cd5` reads.
- `FUN_0110dd81` is described as a string-hash helper because its two arguments
  and its comparison results fit the dispatcher. Its internal algorithm is not
  recovered here.
- The field at `+0x8` in `0xafea4` is read as the velocity slot from the
  `script.velocity.value` name and the source analogue; the body itself only
  proves the store offset.
- No shell command was executed and no UI state was observed. The branch order
  is static.

## Regenerate

```text
python evidence/deep/coverage/scout-capture.py --ticket T-87 --rva 0xaf9dc
python evidence/deep/coverage/scout-capture.py --ticket T-87 --rva 0xafb95
python evidence/deep/coverage/scout-capture.py --ticket T-87 --rva 0xafe46
python evidence/deep/coverage/scout-capture.py --ticket T-87 --rva 0xafea4
python evidence/deep/coverage/scout-capture.py --ticket T-87 --rva 0xb042f
python evidence/deep/coverage/scout-capture.py --ticket T-87 --rva 0xb062d
python evidence/deep/coverage/scout-capture.py --ticket T-87 --rva 0xb0cd5
python evidence/deep/coverage/scout-capture.py --ticket T-87 --rva 0xb0e04
python tools/coverage_ledger.py
```
