# Profile path selection at `0x728b5`

`FUN_00e528b5`, RVA `0x728b5`, VA `0xe528b5`: 240 bytes, 88 instructions, `ret`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `b3e4e19869ce1c1eefc15e9c55649f4aea997975d87b9b25b5afcb0879aae966`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x728b5.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t140-0x728b5.json).

<!-- procedure-contracts: 0x728b5 -->

## Observed contract

Stack cookie `[ebp-4]` from `[0x123c034]`, checked via `__security_check_cookie` `0xe52e4c`. Calls `FUN_0110e7c7` (`0x110e7c7`) with `&[ebp-8]`, then `FUN_0110e7d7` (`0x110e7d7`) with `[ebp-8]` to obtain a selector/value in `eax` (`edi`). Dispatches on `(value-1)` via a chain of decrements/tests to select a path/string pointer and/or emit log messages to logger `0xb642054` (source `0x1190d44`, facility/format constants `0x1137e44`, `0x1137e94`, `0x1137e70`, `0x1137ebc`) through `FUN_0110d683`/`FUN_0110d6a8`:

- Case leading to `0xe5296d`: sets `edi = 0x1137e28`.
- Case `0xe52966`: sets `edi = 0x1137e34`.
- Case `0xe5295f`: sets `edi = 0x1197578`.
- Case `0xe52932`: logs message (line `0x46`, string `0x1137e70`) and returns `al = 0`.
- Case `0xe5292b`: sets `edi = 0x1137e3c`.
- Default (after exhausting cases): logs selection/value with format `0x1137e94` including `edi` (original selector value) and sets `edi = 0x118d924`, then joins common tail.
- Common tail (reached from selected string cases): logs with `0x1137ebc` and selected `edi` (line `0x50`), sets `al = 1`, and returns.

## Limits and unknowns

- Contracts of `FUN_0110e7c7` / `FUN_0110e7d7` and the meaning of returned selector values/selected string globals are not fully established.
- The exact semantic mapping of each selector case (profile/location kind) is inferred only from selected constants and log text addresses.
- No runtime observation or GPU candidate supports these claims.
