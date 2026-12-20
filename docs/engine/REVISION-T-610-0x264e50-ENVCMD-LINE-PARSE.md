> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x264e50`
> Historical page: `ENVCMD-LINE-PARSE-0x264e50.md`
> Historical page SHA-256: `15c66d85de8a8bc06341e0a038a0e9d7be70448c84a859a3f21eb02fa93890ea`
> Revision ticket: T-610

# Environment command line parse at `0x264e50`

This body copies a command-line string into the environment command dispatcher's
fixed buffer and records whether a line was produced. It is one of the four T-97
procedures the console/environment command dispatcher `FUN_00e4c6a2` calls
directly (`ENVIRONMENT-COMMANDS.md`), at `0x6e13b`; its second caller is the
batch's own `FUN_01044a10` at `0x264e3b`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `60eda1f546770e039655ffac0636773d55ee896511ac18d4eebbdffda3c7efd5`.
Image base `0xde0000`; code addresses are RVAs and bracketed globals, tables and
imports are VAs. Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x264e50.txt` (32 lines), census at
`evidence/deep/coverage/scout-t97-0x264e50.json`. Regenerate both with
`python evidence/deep/coverage/scout-capture.py --ticket T-97 --rva 0x264e50`.

<!-- procedure-contracts: 0x264e50 -->

## Contract

#### RVA `0x264e50` (VA `0x1044e50`) — environment command line parse

**Identity.** The body is not a vtable entry: the little-endian VA `0x1044e50`
does not occur anywhere in the capture's data sections, so no virtual table and
no registration table holds it. Every reach is a direct `call`, from the
dispatcher at `0x6e13b` and from `0x264e3b` inside `FUN_01044a10`.

**Measured behaviour.** The body clears its result first, then takes one early
exit for "no command line":

| site | instruction | effect |
|---|---|---|
| `0x1044e5b` | `mov dword ptr [0x12fa6f8], edi` | result global cleared (edi is zeroed at `0x1044e59`) |
| `0x1044e61` | `test eax, eax` / `je 0x1044e90` | a null argument leaves the result at zero |
| `0x1044e65` | `cmp byte ptr [eax], 0` / `je 0x1044e90` | an empty string takes the same exit, so `""` and `null` are indistinguishable to the caller |

For a non-empty argument the string is copied into the dispatcher's fixed buffer
before the parse:

- `0x1044e6a`..`0x1044e75` push `-1`, the argument pointer, `0x20` and the
  buffer VA `0x63551f4`, then call the import held at IAT slot `0x1133958`.
- `0x1044e7b`..`0x1044e83` push six arguments — `0`, `-1`, `0x5b`, the same
  buffer `0x63551f4`, `0` and `0` — and call `0x10a2310`.
- `0x1044e88` `add esp, 0x28` releases ten argument dwords, which is the four
  pushed for the import plus the six pushed here, so both calls are `stdcall`.
- `0x1044e8b` stores the second call's return in `0x12fa6f8`.

`0x5b` is 91, the shared buffer limit for both calls.

## Callers

| caller | site | context |
|---|---|---|
| `FUN_00e4c6a2` | `0x6e13b` | console/environment command dispatcher (`ENVIRONMENT-COMMANDS.md`) |
| `FUN_01044a10` | `0x264e3b` | this batch, `0x264a10` |

## What remains unknown

- The import at IAT slot `0x1133958` is not resolved to a name here; only its
  argument shape (buffer, source, limit, terminator flag) is measured.
- `0x10a2310` lies outside this batch and is not documented, so its contract is
  inferred only from the six arguments pushed into it.
- The meaning of the stored return value — token count, index, or success flag —
  is not established by this body alone.
- No gameplay effect is claimed: nothing here reads or writes a game object.
