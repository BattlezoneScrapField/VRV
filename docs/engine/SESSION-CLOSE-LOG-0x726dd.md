# Session close/log helper at `0x726dd`

`FUN_00e526dd`, RVA `0x726dd`, VA `0xe526dd`: 103 bytes, 42 instructions, `ret`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `5607e9c6bfdfec341e747a8ecb42d000ed2131a161518fafb381f5496f3651f5`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x726dd.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t140-0x726dd.json).

<!-- procedure-contracts: 0x726dd -->

## Observed contract

Takes `this`/context in `ecx` (`mov esi,ecx`), logs via `FUN_0110d683` then `FUN_0110d6a8` to logger `0xb642054` with source `0x1190d44`, facility `0x1137d20`, line `0x7f`.

- Reads object pointer at `[esi+0x1c]` into `edi`/`eax`. If non-null and `[eax+0x14] >= 0x10` uses `[eax]` as a string pointer, else uses `[eax]` path only when short-form indicated; if null uses constant string `0x1197504`. Selects second string from `esi` (inline if `[esi+0x14] < 0x10`, else `[esi]`) and logs format `0x1137da4` with `(string2, string1)`.
- After logging, if `[edi]` (object at `[esi+0x1c]`) is non-null and `[obj+0x24]` is non-null, performs an indirect call through `[obj+0x24]` (virtual/handler). Finally clears `[edi]` to 0 and returns.

Callers observed (census): `0x1089d7`, `0x108a07`, `0x116ee5`, `0x11daf8`.

## Limits and unknowns

- Object/layout semantics for fields `+0x14`, `+0x1c`, and the indirect handler at `+0x24` (and its side effects) are not fully established.
- Exact meaning of the two formatted strings beyond their selection logic is not proven.
- No runtime observation or GPU candidate supports these claims.
