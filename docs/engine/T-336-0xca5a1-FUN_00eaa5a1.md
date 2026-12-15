# FUN_00eaa5a1 (0xca5a1)

- Ticket: T-336
- RVA: `0xca5a1` / VA: `0xeaa5a1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 13 instructions
- Body SHA256: `2876db1e4e6c0d4772a270f3000aa66f7700144a8e36b815effde7711a1f3af2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xca5a1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xca5a1.txt`

<!-- procedure-contracts: 0xca5a1 -->

## Observed static contract
- Direct callees observed: 0xe0c2a (FUN_00ec0c2a)
- Direct callers observed (7 total): 0xaa3e7 (FUN_00e8a3e7), 0xc1e09 (FUN_00ea1de0), 0xca11d (FUN_00eaa11d), 0xcbd6a (FUN_00eabd6a), 0xdcf5c (FUN_00ebcf33), 0xdd414 (FUN_00ebd414), 0xed3dd (FUN_00ecd3dd)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:10, call:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xec0c2a, 0x118aee8

## Supported behavioral claims
This body a 13-instruction body over 59 retained bytes with 7 observed direct callers. Mnemonic profile: mov:10, call:1, xor:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe0c2a (FUN_00ec0c2a). Direct callers (sample): 0xaa3e7 (FUN_00e8a3e7), 0xc1e09 (FUN_00ea1de0), 0xca11d (FUN_00eaa11d), 0xcbd6a (FUN_00eabd6a), 0xdcf5c (FUN_00ebcf33), 0xdd414 (FUN_00ebd414). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xca5a1; no runtime behavior is claimed.

Every claim above is reproducible from the retained census and disassembly; no
quoted string, parameter name, runtime effect or allocation semantic is asserted
without the bytes being present. Shared helpers named by call edges have their
own semantics unclaimed here.

## Unknowns
- Exact argument types, structure layouts and return-value conventions are not
  established from these bytes alone.
- Absolute data references remain addresses; jump or pointer tables are not
  decoded into claimed messages.
- No runtime observation backs any statement in this page.

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00eaa5a1 call 0xec0c2a
00eaa5a6 xor eax eax
00eaa5a8 mov dword ptr [ecx] 0x118aee8
00eaa5ae mov dword ptr [ecx + 0x70] eax
00eaa5b1 mov dword ptr [ecx + 0x74] eax
00eaa5b4 mov dword ptr [ecx + 0x30] eax
00eaa5b7 mov eax ecx
00eaa5b9 mov dword ptr [ecx + 0x60] 0x471c4000
00eaa5c0 mov dword ptr [ecx + 0x64] 0x46742400
00eaa5c7 mov dword ptr [ecx + 0x68] 0x461c4000
00eaa5ce mov dword ptr [ecx + 0x6c] 0x41f00000
00eaa5d5 mov word ptr [ecx + 0x78] 0x100
00eaa5db ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
