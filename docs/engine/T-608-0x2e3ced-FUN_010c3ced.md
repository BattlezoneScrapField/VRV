# FUN_010c3ced (0x2e3ced)

- Ticket: T-608
- RVA: `0x2e3ced` / VA: `0x10c3ced`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 297 bytes, decoded 297 bytes, 82 instructions
- Body SHA256: `3be1d46b40b61e686667953bb745459a55cb7a0e69ba6bff00ee914af1b2239a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-608-0x2e3ced.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2e3ced.txt`

<!-- procedure-contracts: 0x2e3ced -->

## Observed static contract
- Direct callees observed: 0x72e5d (FUN_00e52e5d), 0x7458d (memset), 0x5138a (FUN_00e3138a), 0x32d6a8 (FUN_0110d6a8), 0x404e8 (FUN_00e204e8), 0x2e3e16 (FUN_010c3e16), 0x513c3 (FUN_00e313c3), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (2 total): 0x2df70b (FUN_010bf625), 0x2e3819 (FUN_010c31e2)
- Branch census: `{"calls_direct": 8, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:24, push:20, call:9, pop:5, xor:4, add:3, test:2, jne:2, inc:2, jmp:2, lea:2, cmp:1
- SSE/FPU mnemonics: movss, ucomiss
- Stack memory operands: 1
- Image immediates referenced: 0xe52e5d, 0xe5458d, 0xe3138a, 0x10c3d71, 0x11d0424, 0x11d03bc, 0x11d0860, 0x110d6a8

## Supported behavioral claims
A 82-instruction body over 297 retained bytes with 2 observed direct callers. Mnemonic profile: mov:24, push:20, call:9, pop:5, xor:4, add:3, test:2, jne:2, inc:2, jmp:2, lea:2, cmp:1. Branch census: {"calls_direct": 8, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x72e5d (FUN_00e52e5d), 0x7458d (memset), 0x5138a (FUN_00e3138a), 0x32d6a8 (FUN_0110d6a8), 0x404e8 (FUN_00e204e8), 0x2e3e16 (FUN_010c3e16). Direct callers (sample): 0x2df70b (FUN_010bf625), 0x2e3819 (FUN_010c31e2). SSE/FPU mnemonics: movss, ucomiss. These are static observations from the retained linear decode of 0x2e3ced; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 82 instructions)
```asm
010c3ced push ebp
010c3cee mov ebp esp
010c3cf0 push ecx
010c3cf1 push ebx
010c3cf2 push esi
010c3cf3 push edi
010c3cf4 push 0x88
010c3cf9 mov edi edx
010c3cfb mov ebx ecx
010c3cfd call 0xe52e5d
010c3d02 pop ecx
010c3d03 push 0x88
010c3d08 mov esi eax
010c3d0a push 0
010c3d0c push esi
010c3d0d mov dword ptr [ebp - 4] esi
010c3d10 call 0xe5458d
010c3d15 add esp 0xc
010c3d18 mov ecx esi
010c3d1a call 0xe3138a
010c3d1f mov esi eax
010c3d21 test esi esi
010c3d23 jne 0x10c3d71
010c3d25 push dword ptr [0xb6cdeec]
010c3d2b xor ebx ebx
010c3d2d mov dword ptr [0xb642060] 0x11d0424
010c3d37 inc ebx
010c3d38 mov dword ptr [0xb642058] 0x11d03bc
010c3d42 push 0x11d0860
010c3d47 push 0xb642054
010c3d4c mov dword ptr [0xb64205c] 0xd31
010c3d56 mov dword ptr [0xb642064] ebx
```

## Acceptance
The per-RVA result in [acceptance-t608.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t608.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-608` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
