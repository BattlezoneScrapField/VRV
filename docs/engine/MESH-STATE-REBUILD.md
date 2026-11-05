# Mesh state rebuild: `0x2fd040`

The [coverage ledger](COVERAGE.md) attributes a procedure to a module when one of its instructions
references that module's `__FILE__` string. This page documents a single gap procedure whose bytes
never name a source file, so module binding does not place it; the contract is recovered directly
from the native body and its callees. The procedure has one direct caller — site `0x2fcdd1` inside
`FUN_010dcce0` (`0x2fcce0`) — and that caller is itself an unrecovered [description
row](descriptions/rva-002f.md), so nothing here names what drives the rebuild.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x2fd040.txt` (421 lines).

## Contract

#### `0x2fd040` — two-path mesh record rebuild (1,845 bytes)

Inventory name `FUN_010dd040`; body SHA-256 `7e187918be14ea56e152407b44f4b761ccd1eb0fe330afe42bfd602fb9e5de0d`;
421 decoded instructions over 1,845 bytes; 5 direct call sites (3 distinct targets); 17 conditional
jumps, 3 exits (`ret` at `0x10dd09b`, `0x10dd48f`, `0x10dd774`); no strings. Direct callers: one,
`FUN_010dcce0` at `0x2fcdd1`.

The body takes `this` in `ECX` (the destination mesh object) and a source record in `EDX`. It
reserves a 0xea80-byte stack frame through `0xe54530`, installs a `/GS` cookie from `[0x123c034]`
(xored with `EBP`, stored at `[ebp-4]`), and every exit re-xors and calls the cookie check routine
`0xe52e4c` before `ret`. The return value is carried in `AL`. Everything below is read from the
decoded instructions; the *purpose* reading ("render-mesh state refresh from a CPU-side record") is
a bounded hypothesis, named only where the field roles pin it.

**Gate (pinned).** Bit 1 of `[this+0x328]` selects the path. When the bit is clear the body skips
the gate entirely and enters the copy path at `0x10dd09c`. When the bit is set, the body requires
the source record to be internally consistent: `[rec+0x100]` must equal `[rec+0x114]` (`cmp eax`
at `0x10dd07a`, `jne` exits) and then `[rec+0x110]` (`cmp` at `0x10dd082`, `je` enters the path at
`0x10dd09c`); any mismatch returns `AL=0` (`0x10dd08a`–`0x10dd09b`) without writing any
destination field. The flag is re-tested at `0x10dd0df` (`test edx,edx`; `je 0x10dd490`): the clear
bit drives the path starting at `0x10dd490`, the set bit the path starting at `0x10dd0e7`.

**Count mirrors (pinned).** Both paths first mirror the source counts into the destination object:
`[this+0x330] = [rec+0x100]` (`0x10dd0a2`), `[this+0x340] = [rec+0x114]` (`0x10dd0ae`),
`[this+0x350] = [rec+0x110]` (`0x10dd0ba`), `[this+0x380] = [rec+0x104]` (`0x10dd0c6`), and the
duplicates `[this+0x36c] = [rec+0x100]` (`0x10dd0cc`) and `[this+0x378] = [rec+0x104]`
(`0x10dd0d2`).

**Per-vertex copy loops (pinned).** Loop A (`0x10dd100`, `V = [rec+0x100]` iterations, `jb` at
`0x10dd1be`) copies, per vertex: a 0x1c-byte blob (16-byte `movups`, 8-byte `movq`, 4-byte tail)
from the table at `[[rec+0x144]+8]` advancing a byte cursor to `[this+0x3a8]` + the same cursor; a
`float3` from `[rec+0x120]` (12-byte stride) to `[this+0x338]`; a `float3` from `[rec+0x130]` to
`[this+0x348]`; and an 8-byte pair from `[rec+0x12c]` to `[this+0x358]`. Loop B
(`0x10dd4b0`, same `V` bound, `jb` at `0x10dd524`) copies only the 0x1c-byte blobs and the
`[rec+0x120]` → `[this+0x338]` float3s; the `[this+0x348]` and `[this+0x358]` tables are then
filled by its facet loop and an unconditional pairs pass (`0x10dd530`, `[edi+0x110]` iterations,
8-byte pairs from `[rec+0x12c]` → `[this+0x358]`).

**Facet records (pinned).** The facet loop (`0x10dd200` on path A, `0x10dd5a2` on path B) walks
`F = [this+0x380]` facets (`jb` at `0x10dd477` / `0x10dd75c`; the count-zero case skips via `je`
`0x10dd1d6` / `jbe` `0x10dd58a`) over the 0x20-stride table `[rec+0x134]` and writes one
0x14-byte record (cursor `+0x14` per facet) into `[this+0x388]`. Record field map, from the
decoded writes: word `+0` is facet word `+0` (`0x10dd214` / `0x10dd5b4`); words `+2/+4/+6`
are three u16 indices read from `[rec+0x124]` at `+0/+4/+8` of the record's 0x0c-per-facet
cursor (`0x10dd22b`, `0x10dd23c`, `0x10dd251` on path A; `0x10dd5bd`, `0x10dd5cb`, `0x10dd5da` on
path B). Path A mirrors those three indices into words `+8..+0x12` (`+8=v1`, `+0xa=v2`,
`+0xc=v3`, `+0xe=v1`, `+0x10=v2`, `+0x12=v3`; sites `0x10dd255`–`0x10dd26f`). Path B instead
fills `+8..+0x12` from six further facet words — `+0x14`, `+0x18`, `+0x1c`, `+0x8`, `+0xc`,
`+0x10` (sites `0x10dd5ee`, `0x10dd5f8`, `0x10dd60c`, `0x10dd61b`, `0x10dd62a`, `0x10dd639`).

**Keyed materialization (pinned).** Path A keys each facet's words `+0x14`, `+0x18`, `+0x1c`
(`0x10dd28b`, `0x10dd2d8`, `0x10dd321`) and copies 12 bytes from `[rec+0x130] + key*12` into
`[this+0x348] + key*12` (sites `0x10dd2aa`, `0x10dd2f3`, `0x10dd33c`), unconditionally. It also
re-keys 8-byte pairs from `[rec+0x12c] + fword*8` (facet words `+0x8`, `+0xc`, `+0x10`) into
`[this+0x358] + rword*8`, where `rword` is record word `+2`, `+4` or `+6` (sites `0x10dd389`,
`0x10dd3d4`, `0x10dd41f`). Path B does the 12-byte copy under a seen-gate: it first fills
`[rec+0x114]` bytes at `[ebp-0xea64]` with `0xff` through `0xe5458d` (`0x10dd55f`–`0x10dd571`),
then per key checks `byte [ebp+key-0xea64] == 0xff` (`0x10dd64e`, `0x10dd69d`, `0x10dd6ec`),
materializes `[rec+0x130] + key*12` → `[this+0x348] + key*12` only then (sites `0x10dd66e`,
`0x10dd6bd`, `0x10dd70c`), and marks the byte `1` (`0x10dd684`, `0x10dd6d3`, `0x10dd722`). A key
is materialized exactly once per rebuild under this gate.

**Epoch and extents.** Every path exits with `AL=1`; the body writes nothing to the destination
before the count mirrors. The destination table offsets live in the `0x328..0x3a8` window of
`this`, and the source record fields at `0x100..0x144` — both bounded by this body's reads and
writes only.

## Limits

Direct evidence ends at the two calling frames. `FUN_010dcce0` is an unrecovered description row,
so the record layout reading above (vertex count, facet count, mirror counts, attribute tables) is
pinned to offsets, not to named engine fields; the helper targets `0xe54530` (frame sizing),
`0xe5458d` (fixed-value fill) and `0xe52e4c` (cookie check) are the same utility trio other
[engine pages](CORE-MESH-READ-REST.md) already bind, and they are not re-derived here. The body has
no `__FILE__` string and no other string reference, so module attribution never lands it.

Regenerate with `python tools/coverage_ledger.py`; verify with `python tools/verify_coverage.py`.
