# FUN_00fcf7e1 (0x1ef7e1)

- Ticket: T-519
- RVA: `0x1ef7e1` / VA: `0xfcf7e1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 127 bytes, decoded 127 bytes, 54 instructions
- Body SHA256: `542c2dd7ce6afec5f279b178ece2aee2e540bb9a57d670ecb8ebf8157c010922`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-519-0x1ef7e1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ef7e1.txt`

<!-- procedure-contracts: 0x1ef7e1 -->

## Observed static contract
- Direct callees observed: 0x1ef7e1 (FUN_00fcf7e1)
- Direct callers observed (4 total): 0x1564b1 (FUN_00f364a1), 0x1564d6 (FUN_00f364a1), 0x18daf3 (FUN_00f6dacc), 0x1ef844 (FUN_00fcf7e1)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:14, push:8, movsd:7, lea:6, cmp:3, jae:3, pop:3, add:2, test:2, inc:1, je:1, call:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 10
- Image immediates referenced: 0xfcf7ff, 0xfcf818, 0xfcf833, 0xfcf84c, 0xfcf7e1, 0xfcf7ee

## Supported behavioral claims
A 54-instruction body over 127 retained bytes with 4 observed direct callers. Mnemonic profile: mov:14, push:8, movsd:7, lea:6, cmp:3, jae:3, pop:3, add:2, test:2, inc:1, je:1, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0x1ef7e1 (FUN_00fcf7e1). Direct callers (sample): 0x1564b1 (FUN_00f364a1), 0x1564d6 (FUN_00f364a1), 0x18daf3 (FUN_00f6dacc), 0x1ef844 (FUN_00fcf7e1). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x1ef7e1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 54 instructions)
```asm
00fcf7e1 push ebp
00fcf7e2 mov ebp esp
00fcf7e4 push ecx
00fcf7e5 push ebx
00fcf7e6 mov ebx dword ptr [ebp + 0xc]
00fcf7e9 push esi
00fcf7ea push edi
00fcf7eb mov dword ptr [ebp - 4] ecx
00fcf7ee mov edx dword ptr [ebx]
00fcf7f0 mov edi dword ptr [ebp + 8]
00fcf7f3 cmp edx dword ptr [ebp + 0x10]
00fcf7f6 jae 0xfcf7ff
00fcf7f8 mov dword ptr [edi + edx*4] ecx
00fcf7fb inc dword ptr [ebx]
00fcf7fd mov edx dword ptr [ebx]
00fcf7ff lea eax [edx + 3]
00fcf802 cmp eax dword ptr [ebp + 0x10]
00fcf805 jae 0xfcf818
00fcf807 lea edi [edi + edx*4]
00fcf80a lea esi [ecx + 0x130]
00fcf810 movsd dword ptr es:[edi] dword ptr [esi]
00fcf811 movsd dword ptr es:[edi] dword ptr [esi]
00fcf812 movsd dword ptr es:[edi] dword ptr [esi]
00fcf813 add dword ptr [ebx] 3
00fcf816 mov edx dword ptr [ebx]
00fcf818 lea eax [edx + 4]
00fcf81b cmp eax dword ptr [ebp + 0x10]
00fcf81e mov eax dword ptr [ebp + 8]
00fcf821 jae 0xfcf833
00fcf823 lea esi [ecx + 0xd0]
00fcf829 lea edi [eax + edx*4]
00fcf82c movsd dword ptr es:[edi] dword ptr [esi]
```

## Acceptance
The per-RVA result in [acceptance-t519.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t519.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-519` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
