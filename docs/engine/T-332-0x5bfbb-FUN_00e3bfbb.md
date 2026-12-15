# FUN_00e3bfbb (0x5bfbb)

- Ticket: T-332
- RVA: `0x5bfbb` / VA: `0xe3bfbb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 88 bytes, decoded 88 bytes, 34 instructions
- Body SHA256: `06fd3f61620b2338967c9c11a85037ef63f9a374534790d77e7d3f24077159fe`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x5bfbb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5bfbb.txt`

<!-- procedure-contracts: 0x5bfbb -->

## Observed static contract
- Direct callees observed: 0x623a3 (FUN_00e423a3), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x5c153 (FUN_00e3c013)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:8, xor:4, call:2, sub:1, cmp:1, jne:1, test:1, je:1, lea:1, inc:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x123c034, 0xe3c006, 0xe3c006, 0xe423a3, 0xe52e4c

## Supported behavioral claims
This body a 34-instruction body over 88 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:8, xor:4, call:2, sub:1, cmp:1, jne:1, test:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x623a3 (FUN_00e423a3), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x5c153 (FUN_00e3c013). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5bfbb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 34 instructions)
```asm
00e3bfbb push ebp
00e3bfbc mov ebp esp
00e3bfbe sub esp 0xc
00e3bfc1 mov eax dword ptr [0x123c034]
00e3bfc6 xor eax ebp
00e3bfc8 mov dword ptr [ebp - 4] eax
00e3bfcb push esi
00e3bfcc xor esi esi
00e3bfce cmp dword ptr [ecx + 8] esi
00e3bfd1 jne 0xe3c006
00e3bfd3 mov eax dword ptr [ecx + 0x7fc]
00e3bfd9 mov dword ptr [ecx] esi
00e3bfdb mov dword ptr [ecx + 4] esi
00e3bfde mov dword ptr [ecx + 8] 1
00e3bfe5 test eax eax
00e3bfe7 je 0xe3c006
00e3bfe9 push 4
00e3bfeb push esi
00e3bfec push esi
00e3bfed push dword ptr [ecx + 0x808]
00e3bff3 mov dword ptr [ebp - 8] edx
00e3bff6 lea esi [ebp - 8]
00e3bff9 xor edx edx
00e3bffb push esi
00e3bffc push eax
00e3bffd inc edx
00e3bffe call 0xe423a3
00e3c003 add esp 0x18
00e3c006 mov ecx dword ptr [ebp - 4]
00e3c009 xor ecx ebp
00e3c00b pop esi
00e3c00c call 0xe52e4c
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
