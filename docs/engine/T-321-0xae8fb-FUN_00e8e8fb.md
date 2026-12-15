# FUN_00e8e8fb (0xae8fb)

- Ticket: T-321
- RVA: `0xae8fb` / VA: `0xe8e8fb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 45 bytes, decoded 45 bytes, 21 instructions
- Body SHA256: `18522e3e019321d2ca1540c1d40518577f1bdd96b82a36ef88936867e1f71df0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-321-0xae8fb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xae8fb.txt`

<!-- procedure-contracts: 0xae8fb -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0xae8e3 (FUN_00e8e8e3)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:5, call:2, pop:2, xor:1, test:1, je:1, rep stosd:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xe8e926, 0xe8e8e3

## Supported behavioral claims
This body a 21-instruction body over 45 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:5, call:2, pop:2, xor:1, test:1, je:1, rep stosd:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0xae8e3 (FUN_00e8e8e3). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xae8fb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00e8e8fb push ebp
00e8e8fc mov ebp esp
00e8e8fe push ecx
00e8e8ff push 0x20
00e8e901 mov ecx 0x14982c8
00e8e906 call 0x110c613
00e8e90b mov edx eax
00e8e90d xor eax eax
00e8e90f mov dword ptr [ebp - 4] edx
00e8e912 test edx edx
00e8e914 je 0xe8e926
00e8e916 push edi
00e8e917 push 8
00e8e919 pop ecx
00e8e91a mov edi edx
00e8e91c rep stosd dword ptr es:[edi] eax
00e8e91e mov ecx edx
00e8e920 call 0xe8e8e3
00e8e925 pop edi
00e8e926 leave
00e8e927 ret
```

## Acceptance
The per-RVA result in [acceptance-t321.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t321.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-321` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
