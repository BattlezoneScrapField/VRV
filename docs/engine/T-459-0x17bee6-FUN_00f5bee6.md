# FUN_00f5bee6 (0x17bee6)

- Ticket: T-459
- RVA: `0x17bee6` / VA: `0xf5bee6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 18 instructions
- Body SHA256: `8a1ff3942a9a2c3468682714d871cb06185f5666f9a0e13c74711f77cfeedb9f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-459-0x17bee6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17bee6.txt`

<!-- procedure-contracts: 0x17bee6 -->

## Observed static contract
- Direct callees observed: 0x1547f9 (FUN_00f347f9)
- Direct callers observed (1 total): 0x17bea8 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:4, call:1, xor:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf347f9, 0x11a47ec

## Supported behavioral claims
This body a 18-instruction body over 55 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:4, call:1, xor:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x1547f9 (FUN_00f347f9). Direct callers (sample): 0x17bea8 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x17bee6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00f5bee6 push ebp
00f5bee7 mov ebp esp
00f5bee9 push ecx
00f5beea push esi
00f5beeb mov esi ecx
00f5beed push ecx
00f5beee mov dword ptr [ebp - 4] esi
00f5bef1 call 0xf347f9
00f5bef6 xor eax eax
00f5bef8 mov dword ptr [esi] 0x11a47ec
00f5befe mov dword ptr [esi + 0x590] eax
00f5bf04 mov dword ptr [esi + 0x594] eax
00f5bf0a mov dword ptr [esi + 0x598] eax
00f5bf10 mov dword ptr [esi + 0x59c] eax
00f5bf16 mov eax esi
00f5bf18 pop esi
00f5bf19 leave
00f5bf1a ret 4
```

## Acceptance
The per-RVA result in [acceptance-t459.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t459.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-459` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
