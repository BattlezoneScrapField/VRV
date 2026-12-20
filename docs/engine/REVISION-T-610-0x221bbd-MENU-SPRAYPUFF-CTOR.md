> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x221bbd`
> Historical page: `MENU-SPRAYPUFF-CTOR-0x221bbd.md`
> Historical page SHA-256: `f31c9f05a2a3d8236dd2cd09e4ee78df59941680630f4960e8f83396554193f4`
> Revision ticket: T-610

# MENU spraypuff effect constructor at `0x221bbd`

17 instructions in a 74-byte body (`FUN_01001bbd`, RVA `0x221bbd`, VA `0x01001bbd`). Thiscall constructor: `ecx` = the object (`esi`), `[ebp+8]` and `[ebp+0xc]` are the two forwarded arguments; `ret 8` at `0x221c04` pops them. Two inbound sites, both in `FUN_00f1d950`: `0x13db52` and `0x13dc25`. Four callee sites: the prologue `0xe539f5`, the base constructor `0x1001b68`, the key hash `0x100aa34`, and the epilogue `0xe539be`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `d04a68a54002ce164ce2a1387710d992357358e9bd2e0efd72f24377abbf9429`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x221bbd.txt` (17 lines); census `evidence/deep/coverage/scout-t111-0x221bbd.json`.

<!-- procedure-contracts: 0x221bbd -->

## Contract

**Base first.** `0x221bc9` keeps `ecx` in `esi`, then `0x221bce`–`0x221bd4` pushes `[ebp+0xc]`, pushes `[ebp+8]` and calls `0x1001b68`. The base constructor therefore receives the same object and both arguments before any derived field is written.

**Vtable and a float field.** `0x221bdd` loads `ecx = 0x11be730`, reads `spraypuff` there, and `0x221be2` stores the vtable pointer `0x11be74c` at `[esi]`. `0x221be8` stores `0x3f800000` (`1.0f`) at `[esi+0x168]`, so this class initialises a float member to one while the sibling effect does not.

**Key hash.** `0x221bf2` calls `0x100aa34` with `ecx = 0x11be730` (the `spraypuff` literal) and stores the returned 32-bit value at `[esi+0x174]`. `0x100aa34` folds the string byte by byte (the standard 32-bit FNV-1a seed and prime are visible in its own body), so the field is a name hash rather than a pointer.

**Return.** `0x221bfd` copies `esi` into `eax`, runs the epilogue and returns `this` with `ret 8`.

## Acceptance

`python tools/research_batch.py --rva 0x221bbd --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 17 instructions with 0 undecoded bytes. The two inbound sites are the census `callers` list and the four callee sites are the census `calls` list.

## What remains unknown

- `0x1001b68` is a call target inside the same range but is not an inventory procedure start; its role is read as "base constructor" from the argument forwarding and from the vtable store that follows, not from its own body.
- `0x11be74c` is a vtable pointer but the vtable's slots are not walked here; no virtual method of this class is identified.
- The float field at `[+0x168]` has no reader in this batch, so "initial opacity/scale of one" is not claimed.
- The two literal names decode as `spraypuff` at `0x11be730`; the sibling constructor hashes a different literal, but the mapping from name to effect behaviour is not established.
- The caller `FUN_00f1d950` constructs both effects at four sites; which condition picks this constructor at `0x13db52`/`0x13dc25` is outside this body.
- No GPU candidate contributed to any claim here.