# FUN_00f2d5ad (0x14d5ad)

- Ticket: T-327
- RVA: `0x14d5ad` / VA: `0xf2d5ad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 89 bytes, decoded 89 bytes, 31 instructions
- Body SHA256: `eae901432040f3c2b80a1bd224a1464c669d3f57c0264622af3b744c0262cd0e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0x14d5ad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14d5ad.txt`

<!-- procedure-contracts: 0x14d5ad -->

## Observed static contract
- Direct callees observed: 0x14d5ad (FUN_00f2d5ad)
- Direct callers observed (2 total): 0x14d51a (FUN_00f2d33a), 0x14d5f1 (FUN_00f2d5ad)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, push:7, test:3, pop:3, call:2, jne:2, jmp:1, lea:1, add:1, inc:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf2d5fc, 0x119e804, 0x1133904, 0xf2d5e4, 0xf2d5f6, 0xf2d5ad, 0xf2d5b9

## Supported behavioral claims
This body a 31-instruction body over 89 retained bytes with 2 observed direct callers. Mnemonic profile: mov:8, push:7, test:3, pop:3, call:2, jne:2, jmp:1, lea:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x14d5ad (FUN_00f2d5ad). Direct callers (sample): 0x14d51a (FUN_00f2d33a), 0x14d5f1 (FUN_00f2d5ad). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14d5ad; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 31 instructions)
```asm
00f2d5ad push ebp
00f2d5ae mov ebp esp
00f2d5b0 push esi
00f2d5b1 mov esi dword ptr [ebp + 8]
00f2d5b4 push edi
00f2d5b5 mov edi ecx
00f2d5b7 jmp 0xf2d5fc
00f2d5b9 push 5
00f2d5bb lea eax [esi + 4]
00f2d5be push 0x119e804
00f2d5c3 push eax
00f2d5c4 call dword ptr [0x1133904]
00f2d5ca add esp 0xc
00f2d5cd test eax eax
00f2d5cf jne 0xf2d5e4
00f2d5d1 mov eax dword ptr [edi + 0x8f8]
00f2d5d7 mov dword ptr [edi + eax*4 + 0x8e8] esi
00f2d5de inc dword ptr [edi + 0x8f8]
00f2d5e4 mov eax dword ptr [esi + 0xf4]
00f2d5ea test eax eax
00f2d5ec je 0xf2d5f6
00f2d5ee push eax
00f2d5ef mov ecx edi
00f2d5f1 call 0xf2d5ad
00f2d5f6 mov esi dword ptr [esi + 0xf8]
00f2d5fc test esi esi
00f2d5fe jne 0xf2d5b9
00f2d600 pop edi
00f2d601 pop esi
00f2d602 pop ebp
00f2d603 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t327.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t327.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-327` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
