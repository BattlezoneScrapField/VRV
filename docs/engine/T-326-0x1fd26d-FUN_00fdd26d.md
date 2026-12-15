# FUN_00fdd26d (0x1fd26d)

- Ticket: T-326
- RVA: `0x1fd26d` / VA: `0xfdd26d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 186 bytes, decoded 186 bytes, 41 instructions
- Body SHA256: `0671d034de385d86de0bba5a63ee7a0dbe0b7db857899d663fc0b45ae2124203`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-326-0x1fd26d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fd26d.txt`

<!-- procedure-contracts: 0x1fd26d -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x203e5e (FUN_00fe3e5e), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x1fd38d (unnamed)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:19, push:8, call:5, and:3, add:2, cmp:1, jae:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x1125ab3, 0xe539f5, 0xfe3e5e, 0x11b8894, 0xfdd2f6, 0x11b8858, 0x1191c2c, 0x11b70f0

## Supported behavioral claims
This body a 41-instruction body over 186 retained bytes with 1 observed direct callers. Mnemonic profile: mov:19, push:8, call:5, and:3, add:2, cmp:1, jae:1, pop:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x203e5e (FUN_00fe3e5e), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3). Direct callers (sample): 0x1fd38d (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fd26d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 41 instructions)
```asm
00fdd26d push 4
00fdd26f mov eax 0x1125ab3
00fdd274 call 0xe539f5
00fdd279 mov esi ecx
00fdd27b mov dword ptr [ebp - 0x10] esi
00fdd27e push dword ptr [ebp + 8]
00fdd281 call 0xfe3e5e
00fdd286 and dword ptr [ebp - 4] 0
00fdd28a mov ecx 0x4c0
00fdd28f mov eax dword ptr [0x12a23b0]
00fdd294 mov dword ptr [esi] 0x11b8894
00fdd29a cmp eax ecx
00fdd29c jae 0xfdd2f6
00fdd29e push eax
00fdd29f mov edi 0x11b8858
00fdd2a4 mov dword ptr [0xb642060] 0x1191c2c
00fdd2ae mov dword ptr [0xb642058] edi
00fdd2b4 mov dword ptr [0xb64205c] 0x1b
00fdd2be mov dword ptr [0xb642064] 1
00fdd2c8 mov byte ptr [0xb642069] 1
00fdd2cf mov eax dword ptr [esi + 0x4a0]
00fdd2d5 push ecx
00fdd2d6 add eax 0x28
00fdd2d9 push eax
00fdd2da push 0x11b70f0
00fdd2df push 0xb642054
00fdd2e4 call 0x110d6a8
00fdd2e9 add esp 0x14
00fdd2ec mov ecx edi
00fdd2ee push 0x1c
00fdd2f0 pop edx
00fdd2f1 call 0x110d53a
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
