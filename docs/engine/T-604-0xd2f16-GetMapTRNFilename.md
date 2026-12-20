# GetMapTRNFilename (0xd2f16)

- Ticket: T-604
- RVA: `0xd2f16` / VA: `0xeb2f16`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 72 bytes, decoded 72 bytes, 25 instructions
- Body SHA256: `3a5d46a7cfc0e7f0f5fd1560eed642fb63454e77dfb262a96bfdcb10743916fb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd2f16.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2f16.txt`

<!-- procedure-contracts: 0xd2f16 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_indirect": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:10, mov:5, call:3, add:2, pop:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x113395c, 0x11335f0, 0xeb2f49, 0x118db28, 0x113397c

## Supported behavioral claims
A 25-instruction body over 72 retained bytes with 0 observed direct callers. Mnemonic profile: push:10, mov:5, call:3, add:2, pop:2, test:1, je:1, ret:1. Branch census: {"calls_indirect": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2f16; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00eb2f16 push esi
00eb2f17 push edi
00eb2f18 push 0x12a2e58
00eb2f1d mov edi 0x80
00eb2f22 mov byte ptr [0xb6d9098] 0
00eb2f29 push edi
00eb2f2a mov esi 0xb6d9098
00eb2f2f push esi
00eb2f30 call dword ptr [0x113395c]
00eb2f36 push 0x2e
00eb2f38 push esi
00eb2f39 call dword ptr [0x11335f0]
00eb2f3f add esp 0x14
00eb2f42 test eax eax
00eb2f44 je 0xeb2f49
00eb2f46 mov byte ptr [eax] 0
00eb2f49 push 0x118db28
00eb2f4e push edi
00eb2f4f push esi
00eb2f50 call dword ptr [0x113397c]
00eb2f56 add esp 0xc
00eb2f59 mov eax esi
00eb2f5b pop edi
00eb2f5c pop esi
00eb2f5d ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
