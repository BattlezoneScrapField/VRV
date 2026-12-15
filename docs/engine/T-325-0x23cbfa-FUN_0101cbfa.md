# FUN_0101cbfa (0x23cbfa)

- Ticket: T-325
- RVA: `0x23cbfa` / VA: `0x101cbfa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 147 bytes, decoded 147 bytes, 35 instructions
- Body SHA256: `b6053b94e483c05e85df4359674fb57a4398e26869e2598f6599642bb3f2862c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-325-0x23cbfa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x23cbfa.txt`

<!-- procedure-contracts: 0x23cbfa -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x240456 (FUN_01020456), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x23ccc9 (unnamed)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:8, call:5, add:2, and:1, cmp:1, jae:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x1128e9c, 0xe539f5, 0x1020456, 0x11c10e8, 0x101cc83, 0x11c10b4, 0x1191c2c, 0x11c0308

## Supported behavioral claims
This body a 35-instruction body over 147 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, push:8, call:5, add:2, and:1, cmp:1, jae:1, pop:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x240456 (FUN_01020456), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3). Direct callers (sample): 0x23ccc9 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x23cbfa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
0101cbfa push 4
0101cbfc mov eax 0x1128e9c
0101cc01 call 0xe539f5
0101cc06 mov esi ecx
0101cc08 mov dword ptr [ebp - 0x10] esi
0101cc0b push dword ptr [ebp + 8]
0101cc0e call 0x1020456
0101cc13 and dword ptr [ebp - 4] 0
0101cc17 mov ecx 0x470
0101cc1c mov eax dword ptr [0x12a23b0]
0101cc21 mov dword ptr [esi] 0x11c10e8
0101cc27 cmp eax ecx
0101cc29 jae 0x101cc83
0101cc2b push eax
0101cc2c mov edi 0x11c10b4
0101cc31 mov dword ptr [0xb642060] 0x1191c2c
0101cc3b mov dword ptr [0xb642058] edi
0101cc41 mov dword ptr [0xb64205c] 0x17
0101cc4b mov dword ptr [0xb642064] 1
0101cc55 mov byte ptr [0xb642069] 1
0101cc5c mov eax dword ptr [esi + 0x41c]
0101cc62 push ecx
0101cc63 add eax 0x28
0101cc66 push eax
0101cc67 push 0x11c0308
0101cc6c push 0xb642054
0101cc71 call 0x110d6a8
0101cc76 add esp 0x14
0101cc79 mov ecx edi
0101cc7b push 0x18
0101cc7d pop edx
0101cc7e call 0x110d53a
```

## Acceptance
The per-RVA result in [acceptance-t325.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t325.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-325` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
