# Session switch/teardown handler at `0x72744`

`FUN_00e52744`, RVA `0x72744`, VA `0xe52744`: 256 bytes, 87 instructions, `ret` and indirect tail-jumps.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `f7973c983081172241b3516fb39775b0837c993012c83c23bfbad21e7df5bad6`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x72744.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t140-0x72744.json).

<!-- procedure-contracts: 0x72744 -->

## Observed contract

`this` in `ecx` (`mov esi,ecx`). Two main paths gated by state flags/objects:

- **If `[esi+0x24] != 0`** (`0xe52747`): requires `[esi+0x20]` non-null (else takes error-report path at `0xe527e5`). Saves current `[esi+0x1c]` object and, if its `[obj+0x24]` handler exists, calls it; moves `[esi+0x20]` into `[esi+0x1c]`, clears `[esi+0x20]`, clears `[esi+0x24]` to 0, then logs transition via `FUN_0110d683`/`FUN_0110d6a8` to logger `0xb642054` (source `0x1190d44`, facility `0x1137d20`, line `0xab`, format `0x1137dd8`) using names/strings selected from the new object (`[obj+0x14] >= 0x10 ? [obj] : obj` form) and from `esi`. Invokes `[obj+0x1c]` handler if present, then fetches `[obj+0x20]` and if non-null performs an indirect tail jump `jmp eax` (otherwise returns).
- **If `[esi+0x24] == 0`** (`0xe527d7`): reads `[esi+0x1c]->+0x28` handler; if present tail-jumps to it, else falls through to error path.
- **Error paths**: report via `FUN_0110f78a`/`FUN_0110f7af` with `0x1137d20`/`0x1190d44` and lines `0x99` or `0xc7`, formatting messages `0x1137dc0` or `0x1137df4` using names from `deb23e(this)` / `deb23e([esi+0x1c])`.

## Limits and unknowns

- Full semantics of object fields `+0x1c/+0x20/+0x24` and virtual handlers at offsets `+0x1c/+0x20/+0x24/+0x28` are not fully established.
- Contracts of `0x110f78a`, `0x110f7af`, `0xdeb23e` (name/string helpers) and error conditions are inferred from call/format usage.
- No runtime observation or GPU candidate supports these claims.
