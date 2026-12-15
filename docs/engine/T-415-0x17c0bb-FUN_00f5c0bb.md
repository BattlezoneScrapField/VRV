# FUN_00f5c0bb (0x17c0bb)

- Ticket: T-415
- RVA: `0x17c0bb` / VA: `0xf5c0bb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 72 bytes, decoded 72 bytes, 29 instructions
- Body SHA256: `3ac6a5b5efcecea32bf3e1541cfc36277ecf5c8926189bc62464502630ba3700`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-415-0x17c0bb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17c0bb.txt`

<!-- procedure-contracts: 0x17c0bb -->

## Observed static contract
- Direct callees observed: 0x1532cd (FUN_00f332cd)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:10, mov:8, call:3, pop:3, lea:2, cmp:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf5c0f5, 0x119f354, 0x11a47ac, 0xf332cd

## Supported behavioral claims
This body a 29-instruction body over 72 retained bytes with 0 observed direct callers. Mnemonic profile: push:10, mov:8, call:3, pop:3, lea:2, cmp:1, je:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1532cd (FUN_00f332cd). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x17c0bb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 29 instructions)
```asm
00f5c0bb push ebp
00f5c0bc mov ebp esp
00f5c0be push esi
00f5c0bf mov esi dword ptr [ebp + 8]
00f5c0c2 push edi
00f5c0c3 mov edi ecx
00f5c0c5 cmp dword ptr [esi + 8] 0
00f5c0c9 je 0xf5c0f5
00f5c0cb mov edx dword ptr [esi]
00f5c0cd lea eax [edi + 0x5a4]
00f5c0d3 push 0x119f354
00f5c0d8 push 4
00f5c0da push eax
00f5c0db mov ecx esi
00f5c0dd call dword ptr [edx + 0x38]
00f5c0e0 mov edx dword ptr [esi]
00f5c0e2 lea eax [edi + 0x5a0]
00f5c0e8 push 0x11a47ac
00f5c0ed push 1
00f5c0ef push eax
00f5c0f0 mov ecx esi
00f5c0f2 call dword ptr [edx + 0x4c]
00f5c0f5 push esi
00f5c0f6 mov ecx edi
00f5c0f8 call 0xf332cd
00f5c0fd pop edi
00f5c0fe pop esi
00f5c0ff pop ebp
00f5c100 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t415.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t415.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-415` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
