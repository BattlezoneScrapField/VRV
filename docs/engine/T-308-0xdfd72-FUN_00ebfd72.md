# FUN_00ebfd72 (0xdfd72)

- Ticket: T-308
- RVA: `0xdfd72` / VA: `0xebfd72`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 26 instructions
- Body SHA256: `b7d9b549a7e5ffe14b95f940e182431accb3f21b9e1c0a2e41fb75f56ff34855`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-308-0xdfd72.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdfd72.txt`

<!-- procedure-contracts: 0xdfd72 -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xdfd5e (FUN_00ebfd5e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:8, mov:6, call:3, pop:2, test:1, je:1, add:1, jmp:1, xor:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xebfda6, 0xe5458d, 0xebfd5e, 0xebfda8

## Supported behavioral claims
This body a 26-instruction body over 58 retained bytes with 0 observed direct callers. Mnemonic profile: push:8, mov:6, call:3, pop:2, test:1, je:1, add:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xdfd5e (FUN_00ebfd5e). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdfd72; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00ebfd72 push ebp
00ebfd73 mov ebp esp
00ebfd75 push ecx
00ebfd76 push esi
00ebfd77 push edi
00ebfd78 mov edi 0x80
00ebfd7d mov ecx 0x14b39c8
00ebfd82 push edi
00ebfd83 call 0x110c613
00ebfd88 mov esi eax
00ebfd8a mov dword ptr [ebp - 4] esi
00ebfd8d test esi esi
00ebfd8f je 0xebfda6
00ebfd91 push edi
00ebfd92 push 0
00ebfd94 push esi
00ebfd95 call 0xe5458d
00ebfd9a add esp 0xc
00ebfd9d mov ecx esi
00ebfd9f call 0xebfd5e
00ebfda4 jmp 0xebfda8
00ebfda6 xor eax eax
00ebfda8 pop edi
00ebfda9 pop esi
00ebfdaa leave
00ebfdab ret
```

## Acceptance
The per-RVA result in [acceptance-t308.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t308.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-308` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
