# Script hash dispatch at `0x70c57`

`FUN_00e50c57`, RVA `0x70c57`, VA `0xe50c57`: 361 bytes, 112 instructions, `ret`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `af382b4d5254174337f19157e2d7ad06b76bc320845d02cf4ab367d8c5b4d017`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x70c57.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t140-0x70c57.json).

<!-- procedure-contracts: 0x70c57 -->

## Observed contract

Prologue `push ebp; mov ebp,esp; push esi; push edi`. Reads argument object pointer `[ebp+8]` into `edi` and compares the 32-bit value at `[edi+0x1c]` (loaded at `0xe50c64`) against a set of constant hash/tag values, dispatching to different handlers:

- Comparisons include `0xa398e348` (cascade with `ja/je`), `0x1bffb8be`, `0x43e354ee`, `0x45faea23`, `0x4ce2b3b3`, `0x6282142b`, `0x65c54b6a`, `0xa5f83324`, `0xaad665ab`, `0xb09539f9`, `0xc4fd8f50`, `0xe8ac79e0`.
- Matched cases perform direct calls such as `0xe52bed` (with `edi`), logging/formatting via `0x110d683`/`0x110d6a8` with constants `0x1137840`, `0x118b598`, `0x1190f04`, `0x1263550` and helpers `0xe4926e`, calls `0x1102905`/`0x11067e5`/`0x10f5b28`/`0x1112f6c`/`0x10f612e`/`0x11187d9`/`0x111816b`/`0x1117fbb`/`0xe452ec`/`0xe49053`/`0xe491f9`/`0xe49cbd`/`0xe50dd8` depending on tag, and in some paths tail-merge to `0xe50d96`/`0xe50db9`.
- Default/unmatched path (e.g. after `0xe50d54`) obtains a name/string via `0xe49053`, pushes format string at `0x1137888` and reports via `0x1117fbb`. One path checks `dword [eax+4] == 3` before extracting a value via `0xe49cbd` and calling `0x111816b`; another reports `0x113786c`.
- Notable epilogues include `add esp,0xc` and stack cleanup before `pop edi; pop esi; pop ebp; ret`.

## Limits and unknowns

- Exact semantics/names of hash constants and callee contracts are not fully resolved; only call targets, argument pushes, and control-flow conditions present in the body are claimed.
- Structure layouts at `[edi+0x1c]`, `[eax+4]`, and string/object access through `0xe4926e`/`0xe49053`/`0xe491f9`/`0xe49cbd` remain partly unknown.
- No runtime observation or GPU candidate supports these claims.
