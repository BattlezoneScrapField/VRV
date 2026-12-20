> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1c068c`
> Historical page: `MENU-CONFIG-KEY-PARSER-0x1c068c.md`
> Historical page SHA-256: `fcaf1729e0adee13127e6790404d2d13150d44cfdf0a3200eb2ecb7f9d99d3f1`
> Revision ticket: T-610

# MENU config key parser at `0x1c068c`

244 instructions in a 768-byte body (`FUN_00fa068c`, RVA `0x1c068c`, VA `0x00fa068c`). One register argument: `ecx` (string pointer). The body parses a config line, computes a hash of the key, and dispatches to one of seven handlers based on the hash value. No inbound sites in the inventory. Twelve callee sites (deduped): `0xe5458d` (memset), `0x11335d8` (strnlen), `0x110dd81`, `0xfa098d`, `0xe3d60c`, `0xe41813`, `0xe3c73b`, `0xdf0844`, `0xe3c5d1`, `0xfa0b30`, `0xfa0b08`, and cookie check `0x72e4c` + range check `0x7351e`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `fea4e4c48e08868c607bf82d06b1231f745e7793764debda7abdaa7865fd9274`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x1c068c.txt` (244 lines); census `evidence/deep/coverage/scout-T-112-0x1c068c.json`.

<!-- procedure-contracts: 0x1c068c -->

## Contract

**Input normalization.** `0x1c06a2`–`0x1c06d4` clears two stack buffers (0x504 and 0x104 bytes), computes `strlen` of `ecx+1` via `[0x11335d8]` into `esi`, trims leading spaces from `esi` (loop at `0x1c0704`–`0x1c0708`), then finds the next space from `esi` into `edi` (loop at `0x1c071d`–`0x1c0721`). If no space found, takes the `memset` path at `0x1c0725`–`0x1c073c`.

**Hash computation.** `0x1c073f`–`0x1c074e` calls `0x110dd81` on the trimmed key buffer `[ebp-0x104]`, compares the returned hash against seven constants:

1. `0xa99e6807` → if `esi` null, loads `0xb65cfe8` and jumps to error `0x1c096d`; else if `*esi == '#'` (`0x23`), loads `0xb65cfec` and jumps to error; else calls `0xfa098d` on `esi`, jumps to `0x1c0978`.

2. `0x24db0c85` → `0x1c0783`–`0x1c07c8`: reads `0x129a56c` into `edi`; if null jumps to `0x1c0978`. If `*edi == 0`, jumps to `0x1c07c8`. Otherwise picks `esi` or `0x1185e00`, pushes with `esi`, `0x129a520`, `edi+0x1c`, `0x11fcee4`, calls `0xe3d60c` (string format), then calls `0xe41813` with `edi`/`esi`, clears `0x129a520`, jumps to `0x1c0978`.

3. `0xbc674144` → `0x1c07d4`–`0x1c08ab`: tests `esi`/`edi`; if `*esi == '#'`, loads `0xb65cff4` to error. Else copies up to 0x7f chars to `[ebp-0x84]` (loop at `0x1c0811`–`0x1c0819`), trims trailing spaces (loop at `0x1c0830`–`0x1c084b`), if length > 1 calls `0xe3c73b` with `edi`/`[ebp-0x84]`, then formats with `0x11adf24` and `[ebp-0x504]` via `0xdf0844`, sets marker, jumps to `0x1c0972` (calls `0xfa0b30`). On empty or other conditions, loads various error globals (`0xb65cff0`, `0xb65d140`) and jumps to error `0x1c096d`.

4. `0x38b8cf33` → `0x1c08b0`–`0x1c08ce`: tests `esi`/`edi`; if `esi` null jumps to `0x1c08d0`. Else pushes 1/`esi`, calls `0xe3c5d1`, then formats with `0x123d940`, `0x11adf30`, `[ebp-0x504]` via `0xdf0844`, jumps to `0x1c0882` (marker → `0xfa0b30`). If `esi` null, loads `0xb65d140` to error.

5. `0xae1556f9` → `0x1c08dc`–`0x1c0902`: formats with `0x123d940`, `0xb65cff8`, `[ebp-0x504]` via `0xdf0844`, clears stack marker, jumps to `0x1c096d` (calls `0xfa0b30`).

6. `0xf7be0bbc` → `0x1c0904`–`0x1c0922`: tests `0x129a520`; if non-zero calls `0xfa0b08` and jumps to `0x1c0978`. Else loads `0xb65d008` to error `0x1c096d`.

7. `0xc9fcfe2a` → `0x1c0924`–`0x1c093a`: reads `0x129a570`; if null jumps to `0x1c0978`. Else calls `0x10f8e53`, jumps to `0x1c0978`.

**Default / fallback.** `0x1c093c`–`0x1c0967`: formats `[ebp-0x104]`, `0xb65d00c`, `[ebp-0x504]` via `0xdf0844`, clears marker, calls `0xfa0b30`, loads `0xb65d010`, calls `0xfa0b30` again.

**Error path.** `0x1c096d` clears stack marker, calls `0xfa0b30`, returns.

**Exit.** Standard cookie-checked epilogue at `0x1c0978`–`0x1c0986`. The range-check failure handler at `0x1c0987` calls `0xe5351e`.

## Acceptance

`python tools/research_batch.py --rva 0x1c068c --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 244 instructions with 0 undecoded bytes. No inbound sites; all callee sites are the census `calls` list.

## What remains unknown

- The seven hash constants (`0xa99e6807`, `0x24db0c85`, `0xbc674144`, `0x38b8cf33`, `0xae1556f9`, `0xf7be0bbc`, `0xc9fcfe2a`) are the output of `0x110dd81` on the config key strings; the original key strings are not recovered here.
- The error globals `0xb65cfe8`, `0xb65cfec`, `0xb65cff4`, `0xb65cff0`, `0xb65d140`, `0xb65cff8`, `0xb65d008`, `0xb65d00c`, `0xb65d010` are loaded on mismatch; their contents and writers are outside this body.
- `0xfa098d`, `0xe3d60c`, `0xe41813`, `0xe3c73b`, `0xdf0844`, `0xe3c5d1`, `0xfa0b30`, `0xfa0b08`, `0x10f8e53`, `0x110dd81` are callees outside this page; their contracts are not reproduced.
- The format string literals `0x11fcee4`, `0x11adf24`, `0x11adf30`, `0x123d940`, `0x1185e00` are read from `.rdata`; their contents are not restated.
- The global config state at `0x129a56c`, `0x129a520`, `0x129a570`, `0x123d940` is read/written; the full config object model is not in this batch.
- The `0xfa0b30` shared formatter is called with different stack markers; the marker semantics are not established.
- No GPU candidate contributed to any claim here.