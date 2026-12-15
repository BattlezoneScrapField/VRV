# FUN_00fd0eec (0x1f0eec)

- Ticket: T-336
- RVA: `0x1f0eec` / VA: `0xfd0eec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 89 bytes, decoded 89 bytes, 30 instructions
- Body SHA256: `659fa51eafe40d3b1b501ce40acec7757101ead0e5974b1415f491d971ac3f28`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1f0eec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f0eec.txt`

<!-- procedure-contracts: 0x1f0eec -->

## Observed static contract
- Direct callees observed: 0x1efa44 (FUN_00fcfa44), 0x1554c (FUN_00df554c), 0xf7040 (FUN_00ed7040), 0xf7040 (FUN_00ed7040)
- Direct callers observed (2 total): 0x154b75 (FUN_00f34b69), 0x2046c3 (FUN_00fe46b8)
- Branch census: `{"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:8, push:6, call:5, lea:4, pop:4, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfcfa44, 0xdf554c, 0xfd0f3e, 0xed7040, 0xed7040

## Supported behavioral claims
This body a 30-instruction body over 89 retained bytes with 2 observed direct callers. Mnemonic profile: mov:8, push:6, call:5, lea:4, pop:4, test:1, je:1, ret:1. Branch census: {"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1efa44 (FUN_00fcfa44), 0x1554c (FUN_00df554c), 0xf7040 (FUN_00ed7040), 0xf7040 (FUN_00ed7040). Direct callers (sample): 0x154b75 (FUN_00f34b69), 0x2046c3 (FUN_00fe46b8). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f0eec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00fd0eec push ebp
00fd0eed mov ebp esp
00fd0eef push ecx
00fd0ef0 push esi
00fd0ef1 mov esi dword ptr [ebp + 8]
00fd0ef4 push edi
00fd0ef5 push esi
00fd0ef6 mov edi ecx
00fd0ef8 call 0xfcfa44
00fd0efd mov eax dword ptr [esi + 0x2e8]
00fd0f03 lea ecx [edi + 0x310]
00fd0f09 mov dword ptr [edi + 0x2e8] eax
00fd0f0f lea eax [esi + 0x310]
00fd0f15 push eax
00fd0f16 call 0xdf554c
00fd0f1b mov eax dword ptr [edi]
00fd0f1d mov ecx edi
00fd0f1f call dword ptr [eax + 0x88]
00fd0f25 mov edx eax
00fd0f27 test edx edx
00fd0f29 je 0xfd0f3e
00fd0f2b lea ecx [edx + 0x10]
00fd0f2e call 0xed7040
00fd0f33 lea ecx [edx + 0xc0]
00fd0f39 call 0xed7040
00fd0f3e pop edi
00fd0f3f pop esi
00fd0f40 pop ecx
00fd0f41 pop ebp
00fd0f42 ret 4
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
