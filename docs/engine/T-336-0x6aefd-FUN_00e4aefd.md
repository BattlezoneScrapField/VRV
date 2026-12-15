# FUN_00e4aefd (0x6aefd)

- Ticket: T-336
- RVA: `0x6aefd` / VA: `0xe4aefd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 33 bytes, decoded 33 bytes, 16 instructions
- Body SHA256: `d2f562303d90b8d6b3f1bbd49f2899f34db05d2864b113d1a0e41e2514d95016`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x6aefd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x6aefd.txt`

<!-- procedure-contracts: 0x6aefd -->

## Observed static contract
- Direct callees observed: 0x5996d (FUN_00e3996d)
- Direct callers observed (6 total): 0x6ac03 (unnamed), 0x6ac70 (unnamed), 0x7257c (FUN_00e5251b), 0x726c2 (FUN_00e526b6), 0x9c378 (FUN_00e7c36b), 0x9c845 (FUN_00e7c839)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:3, mov:3, pop:2, call:1, test:1, je:1, cmp:1, jne:1, jmp:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe3996d, 0xe4af17, 0xe4af17, 0xe4af19

## Supported behavioral claims
This body a 16-instruction body over 33 retained bytes with 6 observed direct callers. Mnemonic profile: push:3, mov:3, pop:2, call:1, test:1, je:1, cmp:1, jne:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x5996d (FUN_00e3996d). Direct callers (sample): 0x6ac03 (unnamed), 0x6ac70 (unnamed), 0x7257c (FUN_00e5251b), 0x726c2 (FUN_00e526b6), 0x9c378 (FUN_00e7c36b), 0x9c845 (FUN_00e7c839). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x6aefd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00e4aefd push ebp
00e4aefe mov ebp esp
00e4af00 push esi
00e4af01 mov esi dword ptr [ebp + 8]
00e4af04 push esi
00e4af05 call 0xe3996d
00e4af0a test eax eax
00e4af0c je 0xe4af17
00e4af0e cmp dword ptr [eax] esi
00e4af10 jne 0xe4af17
00e4af12 mov eax dword ptr [eax + 4]
00e4af15 jmp 0xe4af19
00e4af17 xor eax eax
00e4af19 pop esi
00e4af1a pop ebp
00e4af1b ret 4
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
