# FUN_00e17bcc (0x37bcc)

- Ticket: T-337
- RVA: `0x37bcc` / VA: `0xe17bcc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 153 bytes, decoded 153 bytes, 66 instructions
- Body SHA256: `895d363a5c222ab7b9f2c6f01d80db6e276320c3a0f6f6906c2892239253c506`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x37bcc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x37bcc.txt`

<!-- procedure-contracts: 0x37bcc -->

## Observed static contract
- Direct callees observed: 0x218d80 (FUN_00ff8d80), 0x219faf (FUN_00ff9faf)
- Direct callers observed (1 total): 0x219825 (FUN_00ff9706)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:16, push:15, lea:6, cmp:4, test:3, inc:3, pop:3, call:2, je:2, jle:2, sub:1, jg:1
- SSE/FPU mnemonics: none
- Stack memory operands: 21
- Image immediates referenced: 0x123d730, 0xff8d80, 0xe17c5f, 0xe17c50, 0xe17c2d, 0xe17c2f, 0xe17c4e, 0xff9faf

## Supported behavioral claims
This body a 66-instruction body over 153 retained bytes with 1 observed direct callers. Mnemonic profile: mov:16, push:15, lea:6, cmp:4, test:3, inc:3, pop:3, call:2. Branch census: {"calls_direct": 2, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x218d80 (FUN_00ff8d80), 0x219faf (FUN_00ff9faf). Direct callers (sample): 0x219825 (FUN_00ff9706). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x37bcc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 66 instructions)
```asm
00e17bcc push ebp
00e17bcd mov ebp esp
00e17bcf sub esp 0x18
00e17bd2 mov eax dword ptr [0x123d730]
00e17bd7 push ebx
00e17bd8 mov ebx ecx
00e17bda mov ecx dword ptr [ebp + 8]
00e17bdd push edi
00e17bde mov dword ptr [ebp - 0x10] ebx
00e17be1 mov eax dword ptr [ebx + eax*4 + 0xc]
00e17be5 mov dword ptr [ebp - 0x18] eax
00e17be8 lea eax [ebp - 0xc]
00e17beb push eax
00e17bec lea eax [ebp - 0x14]
00e17bef push eax
00e17bf0 lea eax [ebp - 8]
00e17bf3 push eax
00e17bf4 lea eax [ebp - 4]
00e17bf7 push eax
00e17bf8 push dword ptr [ebx]
00e17bfa lea eax [ecx + 0x34]
00e17bfd push eax
00e17bfe lea eax [ecx + 0x28]
00e17c01 mov ecx dword ptr [ebp + 0xc]
00e17c04 push eax
00e17c05 call 0xff8d80
00e17c0a mov edi dword ptr [ebp - 0x14]
00e17c0d cmp edi dword ptr [ebp - 0xc]
00e17c10 jg 0xe17c5f
00e17c12 push esi
00e17c13 mov ecx dword ptr [ebx]
00e17c15 mov esi edi
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
