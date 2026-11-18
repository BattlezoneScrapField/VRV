# System ticker line formatter at `0x32cba3`

`FUN_0110cba3`, RVA `0x32cba3`, VA `0x0110cba3`: 657 bytes, 277 instructions, `ret`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `ba400edcd249d13b2e47e2794ad86eb08ebafb9d2755b1444f86f44ae3026d14`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32cba3.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t139-0x32cba3.json).

<!-- procedure-contracts: 0x32cba3 -->

## Observed contract

Stack frame `sub esp,0x58`; stack cookie at `[ebp-4]` (`xor eax,ebp` with `[0x123c034]`, checked via `__security_check_cookie` `0xe52e4c`). The procedure receives `ecx` and `edx` as object/descriptor pointers (`[ebp-0x54] = ecx`, `[ebp-0x58] = edx`) and a byte flag argument `[ebp+0xc]`; it builds an output string into the global buffer at `0xb6df290` (cursor in `esi`, seeded at `0xb6df290` or `0xb6df291`).

- Gate `test [ebp+0xc],al; je 0x110cdec`: when the byte argument is zero the formatting block is skipped and control reaches the tail/return path. Otherwise bit tests over `dword [ebx]` (where `ebx == [ebp-0x58]`) select fields:
  - bit 0 (`test al,1`): reads `byte [ [ecx] + 0x1181d18 ]` and stores it at `0xb6df290`, advancing the base to `0xb6df291`.
  - bit 1 (`test al,2`): indexes a pointer table at `[eax*4 + 0x1181cd8]` (string from the object referenced via `[ecx]`) and appends it with `memcpy` helper `0xe54575`, advancing `esi` by length.
  - bit 2 (`test al,4`): if `[ecx+4] != 0`, appends `'|'` and the string at `[ecx+4]` via `0xe54575`, then pads with spaces (`' '`, `0x20`) via `memset` helper `0xe5458d` to a 0x10-wide field when shorter.
  - bit 3 (`test al,8`): finds the last `\` (`0x5c`) in `[ebx+8]` via `strrchr`-like indirect call `[0x11335f0]`, copies from after it (or from start) into local `[ebp-0x50]` through import `[0x1133958]` (bounded copy shape with limit 0x40), truncates at `'.'` (`0x2e`) if found, then appends `'|'` and the basename padded with spaces to 0x14 via `0xe5458d` and copied with `0xe54575`.
  - bit 4 (`test al,0x10`): appends `':'` and a decimal string of `[eax+0xc]` formatted via `[0x11336f0]` (base 10, buffer `esi`), then pads to 5 characters with spaces via `0xe5458d`.
  - bit 5 (`test al,0x20`): appends `'['`, copies `[eax+0x10]` string via `0xe54575`, appends `']'`.
  - bit 6 (`test al,0x40`): writes `'|'` and copies 8 bytes from `[ebp-0x10]/[ebp-0xc]` filled by `[0x11339a4]` (9-byte block written at `esi+1`..`esi+8`, cursor += 9).
  - bit 7 (`test al,0x80`, signed branch `jns`): writes `'|'` and 8 bytes from values produced by `[0x11339a8]` (same 9-byte append shape).
  - bit 8 (`test eax,0x100`): appends `'|'` and additional decimal/time-like content via `[0x11336f0]` (base 10) as present in the tail (disassembly retained for exact tail sequence).

Branches include repeated `strlen`/scan loops (`mov al,[edi]; inc edi; test al,al; jne`) and width-padding guards (`jle` past fill). Helpers used (from census): direct `0xe54575` (memcpy/move) x4, `0xe5458d` (memset/fill) x4, plus indirect imports at `[0x11335f0]` (char search/strrchr-like), `[0x1133958]` (bounded string copy), `[0x11336f0]` (integer-to-string, two sites), `[0x11339a4]`, `[0x11339a8]`, and security cookie `0xe52e4c`.

## Limits and unknowns

- Import names/precise contracts at `[0x11335f0]`, `[0x11336f0]`, `[0x1133958]`, `[0x11339a4]`, `[0x11339a8]` are not resolved here beyond observed call shapes and argument patterns in the retained disassembly.
- Exact semantic roles of globals/tables `0x1181cd8`, `0x1181d18`, and the structures at `[ecx]`, `[ecx+4]`, `[ecx+8]`, `[ecx+0xc]`, `[ecx+0x10]` and flag word `[ebx]` are not fully established statically.
- The tail handling of bit `0x100` and final termination/output consumption of `0xb6df290` depend on callers/adjacent code; only the formatting writes present in this body are claimed.
- No runtime observation or GPU candidate supports these claims.
