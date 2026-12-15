# FUN_00f0ecee (0x12ecee)

- Ticket: T-326
- RVA: `0x12ecee` / VA: `0xf0ecee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 154 bytes, decoded 154 bytes, 36 instructions
- Body SHA256: `9ae5e71e9cb5d55f547044456d3cb4e4bfcc38463385a4b1c33e2be297defe4e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-326-0x12ecee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x12ecee.txt`

<!-- procedure-contracts: 0x12ecee -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x173220 (FUN_00f53220), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x12ee09 (unnamed)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:8, call:5, and:2, add:2, cmp:1, jae:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x112073c, 0xe539f5, 0xf53220, 0x119a724, 0xf0ed77, 0x119a6d0, 0x1191c2c, 0x11879b4

## Supported behavioral claims
This body a 36-instruction body over 154 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, push:8, call:5, and:2, add:2, cmp:1, jae:1, pop:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x173220 (FUN_00f53220), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3). Direct callers (sample): 0x12ee09 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x12ecee; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00f0ecee push 4
00f0ecf0 mov eax 0x112073c
00f0ecf5 call 0xe539f5
00f0ecfa mov esi ecx
00f0ecfc mov dword ptr [ebp - 0x10] esi
00f0ecff push dword ptr [ebp + 8]
00f0ed02 call 0xf53220
00f0ed07 and dword ptr [ebp - 4] 0
00f0ed0b mov ecx 0x870
00f0ed10 mov eax dword ptr [0x12a23b0]
00f0ed15 mov dword ptr [esi] 0x119a724
00f0ed1b cmp eax ecx
00f0ed1d jae 0xf0ed77
00f0ed1f push eax
00f0ed20 mov edi 0x119a6d0
00f0ed25 mov dword ptr [0xb642060] 0x1191c2c
00f0ed2f mov dword ptr [0xb642058] edi
00f0ed35 mov dword ptr [0xb64205c] 0x1a
00f0ed3f mov dword ptr [0xb642064] 1
00f0ed49 mov byte ptr [0xb642069] 1
00f0ed50 mov eax dword ptr [esi + 0x478]
00f0ed56 push ecx
00f0ed57 add eax 0x28
00f0ed5a push eax
00f0ed5b push 0x11879b4
00f0ed60 push 0xb642054
00f0ed65 call 0x110d6a8
00f0ed6a add esp 0x14
00f0ed6d mov ecx edi
00f0ed6f push 0x1b
00f0ed71 pop edx
00f0ed72 call 0x110d53a
```

## Acceptance
The per-RVA result in [acceptance-t326.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t326.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-326` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
