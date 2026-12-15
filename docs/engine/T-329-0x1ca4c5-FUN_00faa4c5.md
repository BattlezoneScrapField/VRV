# FUN_00faa4c5 (0x1ca4c5)

- Ticket: T-329
- RVA: `0x1ca4c5` / VA: `0xfaa4c5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 129 bytes, decoded 129 bytes, 45 instructions
- Body SHA256: `fc02564bfbe85c68b72c0ebd6b3c1207052868bc1fd995091cf42997594f6b2a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x1ca4c5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ca4c5.txt`

<!-- procedure-contracts: 0x1ca4c5 -->

## Observed static contract
- Direct callees observed: 0xe692 (FUN_00dee692), 0x6502c (FUN_00e4502c), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0x1ca3f8 (FUN_00faa27e), 0x1ca436 (FUN_00faa27e)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:11, push:10, call:5, pop:5, xor:3, lea:3, sub:1, add:1, test:1, je:1, jmp:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0x123c034, 0x118d800, 0xdee692, 0xe4502c, 0xfaa50f, 0xfaa538, 0xdf0844, 0xf9f1e2

## Supported behavioral claims
This body a 45-instruction body over 129 retained bytes with 2 observed direct callers. Mnemonic profile: mov:11, push:10, call:5, pop:5, xor:3, lea:3, sub:1, add:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xe692 (FUN_00dee692), 0x6502c (FUN_00e4502c), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1ca3f8 (FUN_00faa27e), 0x1ca436 (FUN_00faa27e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ca4c5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 45 instructions)
```asm
00faa4c5 push ebp
00faa4c6 mov ebp esp
00faa4c8 sub esp 0x108
00faa4ce mov eax dword ptr [0x123c034]
00faa4d3 xor eax ebp
00faa4d5 mov dword ptr [ebp - 4] eax
00faa4d8 push ebx
00faa4d9 push esi
00faa4da push ecx
00faa4db lea eax [ebp - 0x108]
00faa4e1 mov bl dl
00faa4e3 push 0x118d800
00faa4e8 push eax
00faa4e9 call 0xdee692
00faa4ee lea eax [ebp - 0x108]
00faa4f4 mov byte ptr [ebp - 9] 0
00faa4f8 push eax
00faa4f9 mov byte ptr [ebp - 0x108] bl
00faa4ff call 0xe4502c
00faa504 add esp 0x10
00faa507 test al al
00faa509 je 0xfaa50f
00faa50b mov al 1
00faa50d jmp 0xfaa538
00faa50f lea eax [ebp - 0x108]
00faa515 mov esi 0x129aa60
00faa51a push eax
00faa51b push dword ptr [0xb65d088]
00faa521 push esi
00faa522 call 0xdf0844
00faa527 pop ecx
00faa528 pop ecx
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
