> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x264a10`
> Historical page: `ENVCMD-REBUILD-GRID-0x264a10.md`
> Historical page SHA-256: `a5ca431165752809d055486cbca113c3d7ad84432f382f2fcca0ed3004935a3f`
> Revision ticket: T-610

# Environment command parameter grid rebuild at `0x264a10`

The largest body in the T-97 batch (227 instructions, 1,088 bytes). It clamps the
two count parameters into `[0, 15]`, derives a set of scale floats into fixed
globals, fills a global vector at `0x185fe7c`, then builds a rectangular table of
`rows²` records of `0x140` bytes each in the block at `0x63552b4`, and finally
re-parses the command buffer so the new parameters take effect. The dispatcher
`FUN_00e4c6a2` calls it at `0x6f68f`; `0x2658d0` calls it at `0x1045a11` during
bootstrap.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `739d53eb72e2b9e8b22ddfb8772b630f0a4f7ef0b925cc55ecea86e8dd442d70`.
Image base `0xde0000`; code addresses are RVAs and bracketed globals, tables and
imports are VAs. Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x264a10.txt` (227 lines), census at
`evidence/deep/coverage/scout-t97-0x264a10.json`.

<!-- procedure-contracts: 0x264a10 -->

## Contract

#### RVA `0x264a10` (VA `0x1044a10`) — parameter grid rebuild

**Frame.** `0x1044a13` aligns `esp` down to 8 and reserves `0x10` bytes, so every
call site in the body sees a 16-byte-aligned stack for the `movaps` spills.

**Clamping.** Two parameters are forced into `[0, 15]`, with `edx` loaded from
`push 0xf; pop edx` at `0x1044a47`:

| parameter | sites | rule |
|---|---|---|
| `0x63551dc` | `0x1044a2b` `cmovs eax, 0`, `0x1044a4c` `cmovg eax, edx` | negative → 0, above 15 → 15 |
| `0x63551e0` | `0x1044a5b`, `0x1044a60` | same two clamps |

`0x1044a2e` also mirrors `0x63551d8` into `0x635522c`.

**Derived globals.** `0x1044ad0` writes the float `1.0` to `0x12fa6fc`. Then:

| global | source | site |
|---|---|---|
| `0x63552b0` | `clamped_row_count²` (`imul edx, edx`) | `0x1044b12` |
| `0x12fa6f0` | `2π / max(0x63551d8, eps)` | `0x1044afc` |
| `0x12fa6f4` | `(0x63551d8 / 2) / max(abs_import_result, eps)` | `0x1044b7f` |
| `0x185f7fc` | `0x12fa6f4 × v[0] + d/2` | `0x1044b8f` |
| `0x185f800` | `0x12fa6f4 × v[1] + d` | `0x1044bd0` |
| `0x185f804` | `0x12fa6f4 × v[2] + d/2` | `0x1044bd8` |

where `d` is `0x63551d8`, `v` is the three-float vector at `0x185fe7c`, and every
division uses a `maxss` against the epsilon constant at `0x11fd0a0`. The `abs`
value comes back from the import at `0x11337dc`, whose result is taken with
`fstp` at `0x1044b55` — it is a single-precision math import taking a `double`.

**Vector at `0x185fe7c`.** `0x1044a68` calls `0x111727f` with
`0x6355218 × [0x11fd100]` and stores the result at `0x185fe7c`; `0x1044a85` calls
`0x11172a0` with the same product, `0x1044a8a` flips its sign with
`xorps` against `0x11ff180`, `0x1044a96` clears `0x185fe84`, the negated value goes
to `0x185fe80`, and `0x1044aa5` calls `0x11168d0` with `ecx = 0x185fe7c`. The three
floats are therefore produced as a group and the group is handed to a callee as a
12-byte object.

**Outer loop.** `edi` runs from 0 to `[0x63552b0] - 1` with the cursor starting at
`0x63552bc` and advancing by `0x140` per record (`0x1044e0b`); the loop re-reads
`0x185fe7c`, `0x185fe80` and `0x185fe84` into `xmm5`/`xmm6`/`xmm7` at the bottom
(`0x1044e19`..`0x1044e31`) before jumping back to `0x1044bf9`.

Per record, the scalar and vector stores are:

| field | value | site |
|---|---|---|
| `-8` | `[0x63551e0]` | `0x1044c00` |
| `+4` | `[0x63551f0]` | `0x1044c0f` |
| `-4` | `[0x63551e8]` | `0x1044c26` |
| `+0` | `[0x63551e4]` | `0x1044c35` |
| `+0x108`, `+0x10c`, `+0x110` | linear walk on `0x1044c54`, `0x1044c8d` | `0x1044c5a` etc. |
| `+0x120`, `+0x124`, `+0x128` | `(f - c) × [0x11fd194] + v[k]` | `0x1044cb3`..`0x1044cf8` |
| `+0x12c` | cleared | `0x1044da7` |
| `+0x134` | `[0x63551d8] / max(f, eps)` — the same quotient as `0x12fa6f4` | `0x1044d35` |
| `+0x114`, `+0x118`, `+0x11c` | `+0x134 × (+0x120/+0x124/+0x128) + (+0x108/+0x10c/+0x110)` | `0x1044d4d`..`0x1044d84` |
| `+0x130` | `(f - c) × [0x63551ec] × [0x11fd194] + [0x63551ec]` | `0x1044dd2` |

**Inner loop.** `0x1044dda`..`0x1044e08` runs exactly `0x10` iterations
(`cmp ecx, 0x10`), writing one float per iteration at `+8 + 4·i` of the record and
stopping at `+0x44`. Each value is
`(f(iv) − c) × w × c + idx × w`, where `iv` is the import's argument, `c` is the
constant at `0x11fd1d4`, and `w` is the `fstp` result spilled at `[esp + 0x14]`.
The 16 floats are written forward from `+8`, so the record's table is dense up to
`+0x44` and its tail `+0x48`..`+0x134` holds the scalars listed above.

**Suppression flag.** `0x1044bac` reads byte `0x123d6d6` onto the stack,
`0x1044bbd` clears it for the whole build, and `0x1044e46` restores the saved
value after the tail. Any subsystem that respects `0x123d6d6` is therefore
silenced while the grid is being filled.

**Tail.** `0x1044e36` pushes the buffer `0x63551f4` and calls `0x1044e50`, the
batch member `0x264e50`, then `pop ecx` discards that argument. The source and the
destination of that call's internal copy are the **same buffer**, so the copy the
callee performs is a self-copy; the effect of the call here is the parse and the
rewrite of `0x12fa6f8`, not a copy. `0x1044e4c` restores `esp` from `ebp`, which
discards the aligned frame wholesale.

**Cross-member check.** `0x2658d0` zeroes `0x14004` bytes at `0x63552b0`, and
`0x14004` is exactly `4 + 256 × 0x140`: one count dword plus 256 records. The
clamp to 15 bounds the count at 225 rows, so the writes stay inside the block that
bootstrap cleared.

## What remains unknown

- `0x111727f`, `0x11172a0`, `0x11168d0`, `0x11337dc`, `0x10020bb` and `0x1044e50`'s
  callee contract are not resolved to names; the trigonometric reading of
  `0x12fa6f0`/`0x12fa6f4` follows the `2π`-shaped division and the `fstp` from a
  double-taking import, not a symbol.
- The record layout is measured field by field, but which field is a position,
  a normal, a radius or a colour is not established, and `0x140` stride against
  `0x138` used bytes leaves seven bytes per record untouched by this body.
- `0x123d6d6`'s meaning is unknown; only that it is cleared across the build and
  restored afterwards is measured.
- No gameplay effect is claimed.
