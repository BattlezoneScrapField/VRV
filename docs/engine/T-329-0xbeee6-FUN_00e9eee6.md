# FUN_00e9eee6 (0xbeee6)

- Ticket: T-329
- RVA: `0xbeee6` / VA: `0xe9eee6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 284 bytes, decoded 284 bytes, 54 instructions
- Body SHA256: `911c35b6781f8598c06b03a1eae4fcc4720b16a24fd5e446a92cbea79b30925d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0xbeee6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbeee6.txt`

<!-- procedure-contracts: 0xbeee6 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x146ab1 (FUN_00f26ab1), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0xbf0a0 (unnamed), 0xcd6ba (FUN_00ead6a6)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:20, push:8, and:7, call:5, movaps:4, movups:4, add:2, cmp:1, jae:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x111da05, 0xe539f5, 0xf26ab1, 0x1188f30, 0xe9ef91, 0x118839c, 0x1188ed4, 0x11879b4

## Supported behavioral claims
This body a 54-instruction body over 284 retained bytes with 2 observed direct callers. Mnemonic profile: mov:20, push:8, and:7, call:5, movaps:4, movups:4, add:2, cmp:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x146ab1 (FUN_00f26ab1), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3). Direct callers (sample): 0xbf0a0 (unnamed), 0xcd6ba (FUN_00ead6a6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbeee6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 54 instructions)
```asm
00e9eee6 push 4
00e9eee8 mov eax 0x111da05
00e9eeed call 0xe539f5
00e9eef2 mov esi ecx
00e9eef4 mov dword ptr [ebp - 0x10] esi
00e9eef7 mov edi dword ptr [ebp + 8]
00e9eefa push edi
00e9eefb call 0xf26ab1
00e9ef00 and dword ptr [ebp - 4] 0
00e9ef04 mov ecx 0x990
00e9ef09 mov eax dword ptr [0x12a23b0]
00e9ef0e mov dword ptr [esi] 0x1188f30
00e9ef14 and dword ptr [esi + 0x95c] 0
00e9ef1b and dword ptr [esi + 0x96c] 0
00e9ef22 and dword ptr [esi + 0x97c] 0
00e9ef29 mov dword ptr [esi + 0x98c] 0x3f800000
00e9ef33 cmp eax ecx
00e9ef35 jae 0xe9ef91
00e9ef37 push eax
00e9ef38 mov dword ptr [0xb642060] 0x118839c
00e9ef42 mov dword ptr [0xb642058] 0x1188ed4
00e9ef4c mov dword ptr [0xb64205c] 0x21
00e9ef56 mov dword ptr [0xb642064] 1
00e9ef60 mov byte ptr [0xb642069] 1
00e9ef67 mov eax dword ptr [esi + 0x478]
00e9ef6d push ecx
00e9ef6e add eax 0x28
00e9ef71 push eax
00e9ef72 push 0x11879b4
00e9ef77 push 0xb642054
00e9ef7c call 0x110d6a8
00e9ef81 add esp 0x14
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
