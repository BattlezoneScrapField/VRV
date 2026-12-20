> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x265670`
> Historical page: `ENVCMD-CAPTURE-PARAMETERS-0x265670.md`
> Historical page SHA-256: `960b4bd92098e2defdc2d5ac2f00d5da05c91aec976775a8939bdc3d3685203d`
> Revision ticket: T-610

# Environment command parameter capture at `0x265670`

The read-back half of the pair whose commit half is `0x265780`. It copies the
three interleaved parameter blocks back into the source globals, copies the two
scalars and the receiver field back with them, and then marks the state pending:
byte `0x12fa70c` and dword `0x12fa708` are set to one and `0x12fa6fc` to the float
`1.0`. The console/environment command dispatcher `FUN_00e4c6a2` calls it at
`0x6f6a2` and `0x6fd26`; the third caller is `0x265638` inside `FUN_01044ff0`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `3e4db4138330fbf9cbb73a2c8d39305baccc1625ed72cd3307fc884085d76b6a`.
Image base `0xde0000`; code addresses are RVAs and bracketed globals, tables and
imports are VAs. Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x265670.txt` (59 lines), census at
`evidence/deep/coverage/scout-t97-0x265670.json`.

<!-- procedure-contracts: 0x265670 -->

## Contract

#### RVA `0x265670` (VA `0x1045670`) — parameter capture into the source globals

**Guard.** All three conditions must hold or the body jumps straight to the tail
at `0x1045762`:

| site | condition |
|---|---|
| `0x1045670` | byte `[0x12fa70c]` must be **zero** — a state already pending is not re-captured |
| `0x104567d` | dword `[0x126af14]` must be non-zero |
| `0x104568a` | the receiver at `[0x12fa7b8]` must be non-null; it is used again at `0x104574c` |

**Scalar copies.** `0x1045698`..`0x10456cc` move `0x629f5c4`, `0x629f5c8` and
`0x629f5cc` into `0x12fa780`, `0x12fa784` and `0x12fa788`, holding `0x629f5e4` in
`xmm0` for later.

**Block copies.** Four `movsd` runs of four quadwords each (32 bytes per run),
each preceded by its own `esi`/`edi` pair:

| source | destination | sites |
|---|---|---|
| `0x629f5ec` | `0x12fa710` | `0x10456dc` ×4 |
| `0x629f730` | `0x12fa720` | `0x10456ef` ×4 |
| `0x629f874` | `0x12fa730` | `0x10456fd` ×4 |
| `0x629f9b8` | `0x12fa740` | `0x104570b` ×4 |

Between the first and second run `0x10456dd` reads `[0x63551e0]` into `eax`, which
is stored to `0x12fa7ac` at `0x1045747`.

**Remaining scalars.** The held `xmm0` (`0x629f5e4`) goes to `0x12fa750`, then
`0x629f728` → `0x12fa754`, `0x629f86c` → `0x12fa758`, `0x629f9b0` → `0x12fa75c`.

**Receiver field.** `0x104574c` reads `float [ecx + 0x18]` — `ecx` is the guarded
receiver — into `0x12fa7b0` at `0x1045752`.

**Tail (runs on both paths).**

| site | instruction | effect |
|---|---|---|
| `0x104575a` / `0x1045762` | `mov byte ptr [0x12fa70c], 1` | pending byte set (skipped on the guard path) |
| `0x1045762` | `xor ecx, ecx; call 0x10088d0` | no-argument call; callee outside this batch |
| `0x1045769` | `mov dword ptr [0x12fa708], 1` | pending dword set |
| `0x1045773` | `mov dword ptr [0x12fa6fc], 0x3f800000` | `1.0` |

The guard path skips **only** the byte store at `0x104575a`, not the whole tail:
the call, the dword flag and the `1.0` write happen even when the capture is
refused, which is the mirror image of `0x265780`, whose tail clears the same two
flags. Together the pair is a one-slot handshake: `0x265670` marks pending,
`0x265780` consumes and clears.

## What remains unknown

- `0x126af14` is read once and never written here; what it gates is not
  established by this body.
- `0x10088d0` is not documented; it is called with `ecx = 0` and is reached from
  the guard path as well, so it cannot be a capture-only side effect.
- The meaning of the parameter floats, of `0x63551e0` and of `receiver+0x18` is not
  established; the page records only that they round-trip through this pair.
- No gameplay effect is claimed.
