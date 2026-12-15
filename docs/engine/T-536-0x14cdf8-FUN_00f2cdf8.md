# FUN_00f2cdf8 (0x14cdf8)

- Ticket: T-536
- RVA: `0x14cdf8` / VA: `0xf2cdf8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 178 bytes, decoded 178 bytes, 62 instructions
- Body SHA256: `3028d520a1c61987ea2dfcad20ec9ea858e552c77cb59b6d613c174784767f5e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-536-0x14cdf8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14cdf8.txt`

<!-- procedure-contracts: 0x14cdf8 -->

## Observed static contract
- Direct callees observed: 0x1bf1e2 (FUN_00f9f1e2), 0x14c100 (FUN_00f2c100), 0x19ff5a (FUN_00f7ff5a), 0x14d88b (FUN_00f2d88b), 0x14c97f (FUN_00f2c97f), 0x1733b9 (FUN_00f533b9)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "jumps_conditional": 10, "returns": 1}`
- Mnemonic profile: mov:13, cmp:10, push:9, call:6, pop:6, jne:5, je:4, and:2, xor:2, jle:1, neg:1, sbb:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf2ce3b, 0xf2ce3b, 0xf2ce34, 0xf2ce34, 0x119e860, 0xf9f1e2, 0xf2c100, 0x123d72c

## Supported behavioral claims
A 62-instruction body over 178 retained bytes with 0 observed direct callers. Mnemonic profile: mov:13, cmp:10, push:9, call:6, pop:6, jne:5, je:4, and:2, xor:2, jle:1, neg:1, sbb:1. Branch census: {"calls_direct": 6, "jumps_conditional": 10, "returns": 1}. Resolved callees (sample): 0x1bf1e2 (FUN_00f9f1e2), 0x14c100 (FUN_00f2c100), 0x19ff5a (FUN_00f7ff5a), 0x14d88b (FUN_00f2d88b), 0x14c97f (FUN_00f2c97f), 0x1733b9 (FUN_00f533b9). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14cdf8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 62 instructions)
```asm
00f2cdf8 push ebp
00f2cdf9 mov ebp esp
00f2cdfb and esp 0xfffffff8
00f2cdfe push ecx
00f2cdff push ebx
00f2ce00 push esi
00f2ce01 mov esi ecx
00f2ce03 xor ebx ebx
00f2ce05 push edi
00f2ce06 mov edi dword ptr [ebp + 8]
00f2ce09 cmp dword ptr [esi + 0x8dc] ebx
00f2ce0f jne 0xf2ce3b
00f2ce11 cmp dword ptr [edi + 0x14] ebx
00f2ce14 jne 0xf2ce3b
00f2ce16 cmp dword ptr [edi + 0xc] 0xa
00f2ce1a jle 0xf2ce34
00f2ce1c cmp byte ptr [0x129aa0e] bl
00f2ce22 je 0xf2ce34
00f2ce24 push ecx
00f2ce25 mov eax esp
00f2ce27 mov ecx 0x119e860
00f2ce2c mov dword ptr [eax] ebx
00f2ce2e call 0xf9f1e2
00f2ce33 pop ecx
00f2ce34 mov ecx esi
00f2ce36 call 0xf2c100
00f2ce3b mov eax dword ptr [esi + 0x2e8]
00f2ce41 and eax 0xf
00f2ce44 cmp eax dword ptr [0x123d72c]
00f2ce4a jne 0xf2ce6e
00f2ce4c cmp byte ptr [esi + 0x88a] bl
00f2ce52 jne 0xf2ce6e
```

## Acceptance
The per-RVA result in [acceptance-t536.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t536.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-536` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
