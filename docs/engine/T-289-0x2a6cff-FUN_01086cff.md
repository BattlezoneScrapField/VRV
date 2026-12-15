# FUN_01086cff (0x2a6cff)

- Ticket: T-289
- RVA: `0x2a6cff` / VA: `0x1086cff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 303 bytes, decoded 303 bytes, 103 instructions
- Body SHA256: `87c41e843d0580283204e3b7add8b820eb3badd28dc767d2699ef45ea9451312`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-289-0x2a6cff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2a6cff.txt`

<!-- procedure-contracts: 0x2a6cff -->

## Observed static contract
- Direct callees observed: 0x293790 (FUN_01073790), 0x2939f5 (FUN_010739f5), 0x2abe32 (FUN_0108be32), 0x339000 (__aulldiv), 0x478ee (FUN_00e278ee), 0x2abe32 (FUN_0108be32), 0x102b5 (AddressOrGUID), 0x2a66af (FUN_010866af)
- Direct callers observed (5 total): 0x2a34f3 (unnamed), 0x2a3673 (unnamed), 0x2a37ce (unnamed), 0x2a3df2 (unnamed), 0x2a9a1c (unnamed)
- Branch census: `{"calls_direct": 11, "calls_indirect": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:35, mov:23, call:13, lea:11, sub:4, xor:4, pop:4, je:2, test:1, and:1, cmp:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 27
- Image immediates referenced: 0x112b555, 0x123c034, 0x1086e09, 0x1073790, 0x10739f5, 0x108be32, 0x1119000, 0xe278ee

## Supported behavioral claims
This body a 103-instruction body over 303 retained bytes with 5 observed direct callers. Mnemonic profile: push:35, mov:23, call:13, lea:11, sub:4, xor:4, pop:4, je:2. Branch census: {"calls_direct": 11, "calls_indirect": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x293790 (FUN_01073790), 0x2939f5 (FUN_010739f5), 0x2abe32 (FUN_0108be32), 0x339000 (__aulldiv), 0x478ee (FUN_00e278ee), 0x2abe32 (FUN_0108be32). Direct callers (sample): 0x2a34f3 (unnamed), 0x2a3673 (unnamed), 0x2a37ce (unnamed), 0x2a3df2 (unnamed), 0x2a9a1c (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2a6cff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 103 instructions)
```asm
01086cff push ebp
01086d00 lea ebp [esp - 0x118]
01086d07 sub esp 0x118
01086d0d push -1
01086d0f push 0x112b555
01086d14 mov eax dword ptr fs:[0]
01086d1a push eax
01086d1b sub esp 0x14
01086d1e mov eax dword ptr [0x123c034]
01086d23 xor eax ebp
01086d25 mov dword ptr [ebp + 0x114] eax
01086d2b push ebx
01086d2c push esi
01086d2d push edi
01086d2e push eax
01086d2f lea eax [ebp - 0xc]
01086d32 mov dword ptr fs:[0] eax
01086d38 mov ebx ecx
01086d3a mov dword ptr [ebp - 0x20] ebx
01086d3d mov eax dword ptr [ebx]
01086d3f call dword ptr [eax + 0x3c]
01086d42 test al al
01086d44 je 0x1086e09
01086d4a push 9
01086d4c lea ecx [ebp]
01086d4f call 0x1073790
01086d54 and dword ptr [ebp - 4] 0
01086d58 lea eax [ebp - 0xd]
01086d5b push 1
01086d5d push 8
01086d5f push eax
01086d60 lea ecx [ebp]
```

## Acceptance
The per-RVA result in [acceptance-t289.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t289.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-289` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
