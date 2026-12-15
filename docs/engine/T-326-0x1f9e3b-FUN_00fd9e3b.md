# FUN_00fd9e3b (0x1f9e3b)

- Ticket: T-326
- RVA: `0x1f9e3b` / VA: `0xfd9e3b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 147 bytes, decoded 147 bytes, 35 instructions
- Body SHA256: `b76bdb8a3026581fad93a378ee6356d57c9c2cc4017e04ca7a38d046640a5322`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-326-0x1f9e3b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f9e3b.txt`

<!-- procedure-contracts: 0x1f9e3b -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x1fb477 (FUN_00fdb477), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0x1f9f0a (unnamed), 0x1fe26b (FUN_00fde256)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:8, call:5, add:2, and:1, cmp:1, jae:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x112579c, 0xe539f5, 0xfdb477, 0x11b7f04, 0xfd9ec4, 0x11b7ed0, 0x1185e58, 0x11b70f0

## Supported behavioral claims
This body a 35-instruction body over 147 retained bytes with 2 observed direct callers. Mnemonic profile: mov:15, push:8, call:5, add:2, and:1, cmp:1, jae:1, pop:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x1fb477 (FUN_00fdb477), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3). Direct callers (sample): 0x1f9f0a (unnamed), 0x1fe26b (FUN_00fde256). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f9e3b; no runtime behavior is claimed.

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
00fd9e3b push 4
00fd9e3d mov eax 0x112579c
00fd9e42 call 0xe539f5
00fd9e47 mov esi ecx
00fd9e49 mov dword ptr [ebp - 0x10] esi
00fd9e4c push dword ptr [ebp + 8]
00fd9e4f call 0xfdb477
00fd9e54 and dword ptr [ebp - 4] 0
00fd9e58 mov ecx 0x4e0
00fd9e5d mov eax dword ptr [0x12a23b0]
00fd9e62 mov dword ptr [esi] 0x11b7f04
00fd9e68 cmp eax ecx
00fd9e6a jae 0xfd9ec4
00fd9e6c push eax
00fd9e6d mov edi 0x11b7ed0
00fd9e72 mov dword ptr [0xb642060] 0x1185e58
00fd9e7c mov dword ptr [0xb642058] edi
00fd9e82 mov dword ptr [0xb64205c] 0x1b
00fd9e8c mov dword ptr [0xb642064] 1
00fd9e96 mov byte ptr [0xb642069] 1
00fd9e9d mov eax dword ptr [esi + 0x4a0]
00fd9ea3 push ecx
00fd9ea4 add eax 0x28
00fd9ea7 push eax
00fd9ea8 push 0x11b70f0
00fd9ead push 0xb642054
00fd9eb2 call 0x110d6a8
00fd9eb7 add esp 0x14
00fd9eba mov ecx edi
00fd9ebc push 0x1c
00fd9ebe pop edx
00fd9ebf call 0x110d53a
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
