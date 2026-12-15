# FUN_00e8c2bf (0xac2bf)

- Ticket: T-318
- RVA: `0xac2bf` / VA: `0xe8c2bf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 25 instructions
- Body SHA256: `17c2d856f348a342c6eccdf41c8509d0adb36d98aa5a6df93443519270105ade`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-318-0xac2bf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xac2bf.txt`

<!-- procedure-contracts: 0xac2bf -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xac1f9 (FUN_00e8c1f9), 0x739be (__EH_epilog3)
- Direct callers observed (5 total): 0xca1ad (FUN_00eaa19d), 0xe0c06 (FUN_00ec0bf6), 0xe5053 (FUN_00ec4f28), 0xed2ae (unnamed), 0xed2cc (FUN_00ecd2bc)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:8, push:7, call:5, xor:1, test:1, je:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111d028, 0xe539f5, 0x110c613, 0xe8c304, 0xe5458d, 0xe8c1f9, 0xe539be

## Supported behavioral claims
This body a 25-instruction body over 75 retained bytes with 5 observed direct callers. Mnemonic profile: mov:8, push:7, call:5, xor:1, test:1, je:1, add:1, ret:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xac1f9 (FUN_00e8c1f9), 0x739be (__EH_epilog3). Direct callers (sample): 0xca1ad (FUN_00eaa19d), 0xe0c06 (FUN_00ec0bf6), 0xe5053 (FUN_00ec4f28), 0xed2ae (unnamed), 0xed2cc (FUN_00ecd2bc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xac2bf; no runtime behavior is claimed.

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
00e8c2bf push 4
00e8c2c1 mov eax 0x111d028
00e8c2c6 call 0xe539f5
00e8c2cb mov edi edx
00e8c2cd mov ebx ecx
00e8c2cf push 0x16c
00e8c2d4 mov ecx 0x14980b8
00e8c2d9 call 0x110c613
00e8c2de mov esi eax
00e8c2e0 mov dword ptr [ebp - 0x10] esi
00e8c2e3 xor eax eax
00e8c2e5 mov dword ptr [ebp - 4] eax
00e8c2e8 test esi esi
00e8c2ea je 0xe8c304
00e8c2ec push 0x16c
00e8c2f1 push eax
00e8c2f2 push esi
00e8c2f3 call 0xe5458d
00e8c2f8 add esp 0xc
00e8c2fb mov ecx esi
00e8c2fd push edi
00e8c2fe push ebx
00e8c2ff call 0xe8c1f9
00e8c304 call 0xe539be
00e8c309 ret
```

## Acceptance
The per-RVA result in [acceptance-t318.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t318.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-318` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
