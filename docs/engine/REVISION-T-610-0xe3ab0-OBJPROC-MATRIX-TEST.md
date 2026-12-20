> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe3ab0`
> Historical page: `OBJPROC-MATRIX-TEST-0xe3ab0.md`
> Historical page SHA-256: `46706747aa9f351bed30c188d786713c1138340826435755113bbb2bbe007902`
> Revision ticket: T-610

# Composed basis, zero-offset test and radius clear at `0xe3ab0`

A `thiscall` with no arguments beyond `ecx` and no return value. It composes
the owner's world basis with the object's own basis, runs the same four-call
test sequence as
[OBJPROC-ROT-BASIS-TEST-0xe3848.md](OBJPROC-ROT-BASIS-TEST-0xe3848.md), and
then clears two dwords at `+0x718` and `+0x71c` when a radius is below a
threshold. The composition is nine multiplies and six adds, which is the
signature of a 3×3 by 3×3 product rather than a per-axis rotation.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `1d78551880d9b95685b17ccbed05f69364b9eb84ffa75dd267a2f531e1a633cf`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0xe3ab0.txt` (102 lines), census at
`evidence/deep/coverage/scout-t98-0xe3ab0.json`.

<!-- procedure-contracts: 0xe3ab0 -->

## Contract

#### RVA `0xe3ab0` (VA `0xec3ab0`) — world × local, test, radius clear

**Registers.** `ebx` is `this`; `edi` is `[this + 0x14]`, the world pointer
(`0xec3ac3`). Three dwords at `[ebp - 0x14]`, `[ebp - 0x10]` and `[ebp - 0xc]`
are zeroed at `0xec3ab9`..`0xec3acd`; they form the zero vector handed to the
first test.

**Product.** `0xec3ac8`..`0xec3b4b` multiplies the world rows by the local
rows. Each output component takes one local column and walks the three world
rows:

| output | terms |
|---|---|
| `[ebp - 0x20]` | `world[0x50]·local[0x70] + world[0x60]·local[0x74] + world[0x70]·local[0x78]` |
| `[ebp - 0x1c]` | `world[0x54]·local[0x70] + world[0x64]·local[0x74] + world[0x74]·local[0x78]` |
| `[ebp - 0x18]` | `world[0x58]·local[0x70] + world[0x68]·local[0x74] + world[0x78]·local[0x78]` |

The local basis is the object's own `+0x70`..`+0x78` triple, the same window
the constructor family initialises; the product is therefore *world composed
with local*, not a fresh basis.

**Test sequence.** `0xec3b50` fetches the owner position through `0xdeabb1`
and keeps `eax + 0x30` in `esi`. Then:

| site | call | arguments |
|---|---|---|
| `0xec3b5e` | `0xec5476` | `ecx = this`, `&[ebp - 0x14]` (zero vector) |
| `0xec3b78` | `0xe8344a` | `ecx = [this + 0x14]`, `edx = [this + 0xb8]`, position, zero vector, `0` |
| `0xec3b8b` | `0xe82a06` | `ecx = [this + 0x14]`, `edx = position`, zero vector |
| `0xec3ba9` | `0xec5634` | `ecx = this`, product, position, zero vector, accumulated flag |

**Radius clear.** `0xec3bae`..`0xec3bce` squares the three floats at
`[this + 0x4c]`, `+0x50`, `+0x54`, sums them, converts to double and calls
`dword ptr [0x11337d8]` — an imported single-precision square root. `0xec3be1`
loads `0x11fd520` and `comiss` decides: when the threshold is above the
computed radius (`jbe` not taken at `0xec3bf2`), the body clears
`[world + 0x71c]` and `[world + 0x718]` at `0xec3bf4` and `0xec3bfb`.

**Tail.** `0xec3c04` calls `0xec3c32(this)` and returns.

## What remains unknown

- `[0x11337d8]` is an import slot; the import name is not printed here, so the
  square root is identified by shape and by the single-float argument.
- The two cleared dwords are written with float bit patterns elsewhere in the
  family (`0x3f666666`, `0x3f400000`, `0xbf800000`), so they plausibly hold
  floats, but nothing in this body proves their type or purpose.
- The four callees are the same four addresses used by `0xe3848`; what each
  returns is still unrecovered.
- `0xec3c32`, called at the end, is outside this batch and not documented here.
- No gameplay effect is claimed.
