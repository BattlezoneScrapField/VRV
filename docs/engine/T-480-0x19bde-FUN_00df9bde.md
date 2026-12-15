# FUN_00df9bde (0x19bde)

- Ticket: T-480
- RVA: `0x19bde` / VA: `0xdf9bde`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 74 bytes, decoded 74 bytes, 28 instructions
- Body SHA256: `a8372a48316188f86f29f54f67c6d335e1ee46fd436fd6ab6905c3f034108d94`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-480-0x19bde.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19bde.txt`

<!-- procedure-contracts: 0x19bde -->

## Observed static contract
- Direct callees observed: 0x1f0eb1 (FUN_00fd0eb1)
- Direct callers observed (4 total): 0x133406 (FUN_00f133cb), 0x13346c (FUN_00f133cb), 0x1686dd (FUN_00f486a2), 0x168743 (FUN_00f486a2)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:5, mov:5, pop:5, add:3, imul:2, and:1, call:1, test:1, je:1, inc:1, sub:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfd0eb1, 0xdf9c1b, 0xdf9c09

## Supported behavioral claims
A 28-instruction body over 74 retained bytes with 4 observed direct callers. Mnemonic profile: push:5, mov:5, pop:5, add:3, imul:2, and:1, call:1, test:1, je:1, inc:1, sub:1, jne:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x1f0eb1 (FUN_00fd0eb1). Direct callers (sample): 0x133406 (FUN_00f133cb), 0x13346c (FUN_00f133cb), 0x1686dd (FUN_00f486a2), 0x168743 (FUN_00f486a2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x19bde; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00df9bde push ebp
00df9bdf mov ebp esp
00df9be1 mov eax dword ptr [ebp + 8]
00df9be4 push ebx
00df9be5 push esi
00df9be6 push edi
00df9be7 mov edi ecx
00df9be9 imul esi edi 0xb
00df9bec push 0xb
00df9bee pop ebx
00df9bef and dword ptr [edi*4 + 0x128a3f0] 0
00df9bf7 add esi edx
00df9bf9 mov dword ptr [esi*4 + 0x128a0f0] eax
00df9c00 imul esi edi 0x2c
00df9c03 add esi 0x128a0f0
00df9c09 mov ecx dword ptr [esi]
00df9c0b call 0xfd0eb1
00df9c10 test eax eax
00df9c12 je 0xdf9c1b
00df9c14 inc dword ptr [edi*4 + 0x128a3f0]
00df9c1b add esi 4
00df9c1e sub ebx 1
00df9c21 jne 0xdf9c09
00df9c23 pop edi
00df9c24 pop esi
00df9c25 pop ebx
00df9c26 pop ebp
00df9c27 ret
```

## Acceptance
The per-RVA result in [acceptance-t480.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t480.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-480` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
