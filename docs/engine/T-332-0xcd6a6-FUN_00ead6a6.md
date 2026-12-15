# FUN_00ead6a6 (0xcd6a6)

- Ticket: T-332
- RVA: `0xcd6a6` / VA: `0xead6a6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 147 bytes, decoded 147 bytes, 35 instructions
- Body SHA256: `fb4c170cf01d52d54f01f1ab5a5de9c85e24c7728c257253cc0bbc634fb1a0a3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xcd6a6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcd6a6.txt`

<!-- procedure-contracts: 0xcd6a6 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xbeee6 (FUN_00e9eee6), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0xcd79d (unnamed)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:8, call:5, add:2, and:1, cmp:1, jae:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x111e607, 0xe539f5, 0xe9eee6, 0x118bba4, 0xead72f, 0x118bb6c, 0x1185e58, 0x11879b4

## Supported behavioral claims
This body a 35-instruction body over 147 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, push:8, call:5, add:2, and:1, cmp:1, jae:1, pop:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xbeee6 (FUN_00e9eee6), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3). Direct callers (sample): 0xcd79d (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcd6a6; no runtime behavior is claimed.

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
00ead6a6 push 4
00ead6a8 mov eax 0x111e607
00ead6ad call 0xe539f5
00ead6b2 mov esi ecx
00ead6b4 mov dword ptr [ebp - 0x10] esi
00ead6b7 push dword ptr [ebp + 8]
00ead6ba call 0xe9eee6
00ead6bf and dword ptr [ebp - 4] 0
00ead6c3 mov ecx 0x990
00ead6c8 mov eax dword ptr [0x12a23b0]
00ead6cd mov dword ptr [esi] 0x118bba4
00ead6d3 cmp eax ecx
00ead6d5 jae 0xead72f
00ead6d7 push eax
00ead6d8 mov edi 0x118bb6c
00ead6dd mov dword ptr [0xb642060] 0x1185e58
00ead6e7 mov dword ptr [0xb642058] edi
00ead6ed mov dword ptr [0xb64205c] 0x1b
00ead6f7 mov dword ptr [0xb642064] 1
00ead701 mov byte ptr [0xb642069] 1
00ead708 mov eax dword ptr [esi + 0x478]
00ead70e push ecx
00ead70f add eax 0x28
00ead712 push eax
00ead713 push 0x11879b4
00ead718 push 0xb642054
00ead71d call 0x110d6a8
00ead722 add esp 0x14
00ead725 mov ecx edi
00ead727 push 0x1c
00ead729 pop edx
00ead72a call 0x110d53a
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
