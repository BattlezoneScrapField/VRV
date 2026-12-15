# FUN_00feac7a (0x20ac7a)

- Ticket: T-568
- RVA: `0x20ac7a` / VA: `0xfeac7a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 47 bytes, decoded 47 bytes, 19 instructions
- Body SHA256: `2d31dc8cb6d66822434b7f580e292ea3dd84b2847265b3e7f832ed6161b94957`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-568-0x20ac7a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x20ac7a.txt`

<!-- procedure-contracts: 0x20ac7a -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x11f2bb (FUN_00eff245), 0x11f39c (FUN_00eff245), 0x120d32 (unnamed)
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:3, mov:3, pop:3, sub:1, cdq:1, idiv:1, cmp:1, jae:1, imul:1, add:1, jmp:1, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfeaca2, 0xfeaca5

## Supported behavioral claims
A 19-instruction body over 47 retained bytes with 3 observed direct callers. Mnemonic profile: push:3, mov:3, pop:3, sub:1, cdq:1, idiv:1, cmp:1, jae:1, imul:1, add:1, jmp:1, lea:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x11f2bb (FUN_00eff245), 0x11f39c (FUN_00eff245), 0x120d32 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x20ac7a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00feac7a push ebp
00feac7b mov ebp esp
00feac7d mov eax dword ptr [0x16bb528]
00feac82 sub eax dword ptr [0x16bb524]
00feac88 push edi
00feac89 push 0x70
00feac8b pop edi
00feac8c cdq
00feac8d idiv edi
00feac8f mov edx dword ptr [ebp + 8]
00feac92 pop edi
00feac93 cmp edx eax
00feac95 jae 0xfeaca2
00feac97 imul eax edx 0x70
00feac9a add eax dword ptr [0x16bb524]
00feaca0 jmp 0xfeaca5
00feaca2 lea eax [ecx + 4]
00feaca5 pop ebp
00feaca6 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t568.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t568.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-568` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
