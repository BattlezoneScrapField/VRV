# FUN_00fbb3ee (0x1db3ee)

- Ticket: T-335
- RVA: `0x1db3ee` / VA: `0xfbb3ee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 115 bytes, decoded 115 bytes, 37 instructions
- Body SHA256: `51b7135ddc337f4d70c054e50195531efcbece52c5ae2c77901f8a077b9914c8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1db3ee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1db3ee.txt`

<!-- procedure-contracts: 0x1db3ee -->

## Observed static contract
- Direct callees observed: 0x217b9b (FUN_00ff7b9b)
- Direct callers observed (20 total): 0xc1ae (unnamed), 0xb51d4 (unnamed), 0x19edab (FUN_00f7ec97), 0x19edef (FUN_00f7ec97), 0x19eeec (FUN_00f7ec97), 0x19fa08 (FUN_00f7f9bb), 0x1a125a (FUN_00f8112a), 0x1a12af (FUN_00f8112a)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:14, push:6, cmp:3, jne:3, jmp:3, pop:2, jge:1, test:1, inc:1, call:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xfbb44b, 0xfbb41d, 0xfbb443, 0xfbb431, 0xfbb443, 0xfbb45c, 0xfbb45c, 0x11b214c

## Supported behavioral claims
This body a 37-instruction body over 115 retained bytes with 20 observed direct callers. Mnemonic profile: mov:14, push:6, cmp:3, jne:3, jmp:3, pop:2, jge:1, test:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x217b9b (FUN_00ff7b9b). Direct callers (sample): 0xc1ae (unnamed), 0xb51d4 (unnamed), 0x19edab (FUN_00f7ec97), 0x19edef (FUN_00f7ec97), 0x19eeec (FUN_00f7ec97), 0x19fa08 (FUN_00f7f9bb). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1db3ee; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
00fbb3ee push ebp
00fbb3ef mov ebp esp
00fbb3f1 mov edx ecx
00fbb3f3 push esi
00fbb3f4 mov esi dword ptr [edx + 0x214]
00fbb3fa mov eax dword ptr [edx + 0x218]
00fbb400 cmp esi eax
00fbb402 jge 0xfbb44b
00fbb404 mov eax dword ptr [edx + 0x210]
00fbb40a test eax eax
00fbb40c jne 0xfbb41d
00fbb40e mov ecx dword ptr [edx + 0x204]
00fbb414 mov eax dword ptr [ebp + 8]
00fbb417 mov dword ptr [ecx + esi*4 + 7] eax
00fbb41b jmp 0xfbb443
00fbb41d cmp eax 1
00fbb420 jne 0xfbb431
00fbb422 mov ecx dword ptr [edx + 0x208]
00fbb428 mov eax dword ptr [ebp + 8]
00fbb42b mov dword ptr [ecx + esi*4 + 0x12] eax
00fbb42f jmp 0xfbb443
00fbb431 cmp eax 2
00fbb434 jne 0xfbb45c
00fbb436 mov ecx dword ptr [edx + 0x20c]
00fbb43c mov eax dword ptr [ebp + 8]
00fbb43f mov dword ptr [ecx + esi*4 + 0xa] eax
00fbb443 inc dword ptr [edx + 0x214]
00fbb449 jmp 0xfbb45c
00fbb44b push eax
00fbb44c push esi
00fbb44d push 0x11b214c
00fbb452 push 1
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
