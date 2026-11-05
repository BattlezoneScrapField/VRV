# Vertex alpha ramp and immediate indexed draw: `0x16fc81`

The [coverage ledger](COVERAGE.md) ranks this body in its gap because no instruction in it references
a source-file string: the procedure names no `__FILE__`, calls no named API and reads no printable
literal. Its contract is nevertheless visible in its own bytes — a record loop, a plane ramp with
four readable float constants, a 36-byte vertex packing step, and a fixed draw cluster whose
neighbours do carry strings. This page documents what those bytes measure and marks the parts that
stay unresolved.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x16fc81.txt` (447 lines);
census record at `evidence/deep/coverage/scout-t57-0x16fc81.json`; built by
`evidence/deep/coverage/scout-t57-capture.py`.

## Contract

#### `0x16fc81` — per-record alpha fill and immediate indexed draw (1,839 bytes)

Inventory name `FUN_00f4fc81`; body SHA-256 `57cba1430a2c194bdce3d74804976c0bb78e790e79e64f5d5ad16777f516120c`;
447 decoded instructions over 1,839 bytes with no undecoded remainder; 25 direct calls and no
indirect call; 10 direct jumps, 26 conditional jumps and one exit (`ret 0xc` at `0xf503ad`);
61 in-image immediates, 139 stack-memory operands, no printable string operand. Direct callers:
one — the call site `0x1721e5` inside `FUN_00f520a8` (616 bytes).

The measured signature is `__thiscall` with `this` in `ECX`, `arg1 = [ebp+8]`,
`arg2 = [ebp+0xc]`, `arg3 = [ebp+0x10]`, and a 0xf8-byte frame aligned down by
`and esp,0xfffffff0` (`0xf4fc84`). A stack cookie is loaded from `0x123c034`, parked at
`[esp+0xf4]` and verified at exit through `0xe52e4c` (`0xf4fc8d`–`0xf4fc94`, `0xf503a5`).
The caller passes its own `this+0x25c` as `arg2` and a code it compares against `0x40` before the
call (`cmp eax,0x40` / `je` at `0x1721cf`–`0x1721d2`).

## Two source tables, selected by one byte

`arg1` is dereferenced for a single flag, `[arg1+0x12]`, and `cmovne` pairs choose between three
global addresses on that byte (`0xf4fcab`–`0xf4fcef`):

| Pair | Selected when `[arg1+0x12]` is zero | Selected when non-zero | Role measured below |
| --- | --- | --- | --- |
| 1 | `0x6c8c720` | `0x6ab7b20` | 32-byte source records (position, normal, texture coordinate) |
| 2 | `0x6e9bca0` | `0x6e61320` | dword colour array whose high byte is rewritten |
| 3 | `0x14342a0` | `0x13dc460` | value forwarded to the draw submission |

The addresses are immediates in the body; the pairing is a one-byte switch, not a per-record test.

## Record loop

`this` holds the record count at `[ecx+0x3bc]` (bounds compare at `0xf4fd7a`, loop increment at
`0xf50383`) and the array base at `[ecx+0x3c4]`; each record is 16 bytes (`add edi,0x10` at
`0xf50369`). Two fields are tested non-zero before work starts — a word at `+0` and a dword at `+4`
(`0xf4fdbc`–`0xf4fdd4`) — and a third word at `+0xa` indexes a 0x30-stride table (`imul ecx,eax,0x30`
at `0xf4fd9e`) whose selected entry supplies a pointer through `+0x24`; that pointer plus `0x90` is
the node whose matrix is copied by `FUN_00ffea97` (`call 0xf4fded`; output at `[esp+0xa0]`, four rows
of four floats). The same record contributes two running counters: the word at `+0` is added to
`[esp+0x44]` and the dword at `+4` to `[esp+0x68]` (`0xf50357`–`0xf5036c`).

Four parallel arrays hang off `this`: positions at `+0x338` (12-byte stride), normals at `+0x348`
(12-byte stride), texture coordinates at `+0x358` (8-byte stride) and 16-bit entries at `+0x3d4`
(2-byte stride); all four are pushed to `FUN_00f50e94` at `0xf4ff2a`–`0xf4ff6b`. A tag word is
assembled from `arg3`: `0x18` when `arg3` is zero and `0x1c` otherwise, OR-ed into
`[esi+0x150]` (`0xf4ff8e`–`0xf4ff9d`).

## The ramp

Four float constants are read directly from `.rdata` and their values are exact:

| Address | Value |
| --- | --- |
| `0x11fd824` | `-1.0` |
| `0x11fd27c` | `1.0` |
| `0x11fd520` | `5.0` |
| `0x11fd608` | `51.0` |

The coefficient vector is the node matrix's second column negated: the body multiplies `m4`, `m5`
and `m7` by `-1.0` and the `m0`, `m1`, `m2`, `m8`, `m9`, `m10` entries by a zeroed register
(`xorps xmm4,xmm4` at `0xf4fd00`; the products run `0xf4fe11`–`0xf4feb3`), giving
`a = -m4`, `b = -m5`, `c = -m7`.

The plane bias is assembled from three floats:

- `v = [FUN_00dee39f() + 0x44]` — the accessor at `0xe39f` (22 bytes, no calls) returns the pointer
  whose `+0x44` is doubled (`addss xmm1,xmm1` at `0xf4fd1f`);
- `u = [[[arg2+0xc]+0x24]+0x84]` (`0xf4fd1c`–`0xf4fd3a`);
- `w = [this+0x804]` (`0xf4fd42`–`0xf4fd54`).

The body computes `(u + 2v) − (1 − w)(2v + 5)` (`0xf4fd48`–`0xf4fd71`) and then subtracts
`m12·a + m13·b + m14·c` from it (`0xf4feb7`–`0xf4ff02`). That result is the constant term of the
per-vertex plane.

Per vertex (`0xf5002b`–`0xf50086`) the body reads three floats at offsets 0, 4 and 8 of the 32-byte
source record, forms `d = x·a + y·b + z·c + bias`, and clamps:

- `d > 5.0` → `0xff` (`or cl,0xff` at `0xf50059`);
- `0 < d ≤ 5.0` → `trunc(d · 51.0)` (`mulss` with `0x11fd608`, `cvttss2si` at `0xf50063`–`0xf5006b`);
- `d ≤ 0` → `0` (`xor cl,cl` at `0xf50071`).

Because `51.0 = 255/5`, the ramp maps `[0,5]` onto `[0,255]`. The byte is written at
`colour[index] + 3` with a 4-byte stride (`add esi,3` at `0xf50007`, `mov byte ptr [esi],cl` at
`0xf50073`, `add esi,4` at `0xf5007c`) — the alpha lane of the ARGB dword.

## Packing and draw

A 36-byte output record is assembled per source record (`0xf50106`–`0xf50147`): six dwords copied
from the 32-byte source, two dwords from the next 32-byte source slot, and the colour dword from the
selected colour array at destination offset `0x18`. The layout is therefore position (0–11), normal
(12–23), colour (24–27), texture coordinate (28–35), and `0x24` (36) is the size argument pushed to
`FUN_010a7680` (`0xf5009d`). `FUN_010adcc0` (407 bytes, carries the literal `IBGetDynamic`) supplies
the dynamic index buffer, `memcpy` copies `2·count` bytes (`0xf5015c`), and `FUN_010ade60` (62 bytes,
carries `...\graphics\inde...` and `IndexBuffer::Unlock`) unlocks it.

The submission object is allocated with `push 0x160` through `0x110df68` (`0xf50176`) and
constructed by `FUN_010a92b0` (100 bytes: vtable `0x11ccdd4`, byte `+0x23 = 6`, dword `+0xb8 = 0x23f`,
three floats seeded from `0x12592e0`–`0x12592e8`). Five stage handles come from `FUN_00e003d2` with
indices 0–4 (`0xf501ab`–`0xf5021d`): indices 1–4 land at `+0x28`, `+0x2c`, `+0x30`, `+0x34`, and
index 0 is forwarded to `FUN_010a9440` together with the matrix and the tag byte. That call sets
`+0x24`, `+0xac` and a validity byte at `+0x20` (`0xf5024f`); a 0x40-byte matrix is then copied to
`+0xd0`–`+0x10f` (`0xf50274`–`0xf5029e`). Two `FUN_01098e10` calls supply the renderer scalars:
`+0x4c` becomes `+0x14c` and its square `+0x150`, and `+0x30`/`+0x34`/`+0x38` become
`+0x140`/`+0x144`/`+0x148` (`0xf502a9`–`0xf50305`).

`FUN_010a9320(state,0)` binds the state (`0xf5030d`), the vertex count is divided by 3 to obtain the
triangle count (`div esi` with `esi = 3` at `0xf5031b`), and seven arguments go to `FUN_010a93e0`
(`0xf50339`), which stores two dwords at `+0xb0`/`+0xb4`, two words at `+0x10`/`+0x14`, zero at
`+0x12`, and two dwords at `+0x18`/`+0x1c` before `ret 0x1c` (`0x10a93e0`–`0x10a9418`).
`FUN_010a9500` (207 bytes, three `FUN_00e2dd30` calls under a stack cookie) releases the state at
`0xf5033e`. The failure paths skip to `0xf50391`, where `FUN_010a76c0` (31 bytes, indirect call
through the vtable at `0x13dc040`) releases the buffer.

## Limits

- The matrix owner `FUN_00ffea97` (239 bytes) copies the node's four basis rows, zeroes the
  projective entries at `+0xc`, `+0x1c` and `+0x2c`, and composes cross products; whether `+0x90`
  holds an object-to-world or world-to-object transform is not settled by these bytes, so the ramp
  axis is stated as "the matrix's negated second column", not "world down".
- `FUN_00f50e94` (1,146 bytes, `__alloca_probe`, `memcpy`, `memset`) receives eight arguments — the
  colour vector, the entry array, the normal array, the position array, two stack outputs and the
  record pointer. Its internal math is not read here, so what it does with the tag word is open.
- `FUN_010a7410` and `FUN_010ad5a0` (18 bytes each) are pointer-range predicates against `0xfef0`
  and `0xffef0`; they gate the two stage objects and are reported as range tests, not named APIs.
- The five stage handles are addressed by index; which texture stage each index binds is not pinned
  by these bytes, and no string in the body names a stage.
- No instruction references a `__FILE__` literal, so module binding never places this procedure;
  the module attribution the ledger records for `0x16fc81` comes from this page's citation, not
  from a string in the body.

Regenerate with `python tools/coverage_ledger.py`; verify with `python tools/verify_coverage.py`.
