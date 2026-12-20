# FUN_00ece4af (0xee4af)

- Ticket: T-605
- RVA: `0xee4af` / VA: `0xece4af`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 165 bytes, decoded 165 bytes, 47 instructions
- Body SHA256: `86be26a55e6b800e0a6b2166124f2ead57d8485f7470e350397df9443b8316c9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xee4af.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xee4af.txt`

<!-- procedure-contracts: 0xee4af -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (2 total): 0xef488 (FUN_00ecf38e), 0xf0d7e (FUN_00ed0b43)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 4, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:15, push:8, jmp:3, cmp:2, je:2, test:2, call:2, pop:2, not:1, movzx:1, shr:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x123ce43, 0xece54d, 0xece4cf, 0xece4e2, 0xece4ed, 0xece54f, 0xece54d, 0x1190d44

## Supported behavioral claims
A 47-instruction body over 165 retained bytes with 2 observed direct callers. Mnemonic profile: mov:15, push:8, jmp:3, cmp:2, je:2, test:2, call:2, pop:2, not:1, movzx:1, shr:1, and:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 4, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0xef488 (FUN_00ecf38e), 0xf0d7e (FUN_00ed0b43). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xee4af; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 47 instructions)
```asm
00ece4af push ebp
00ece4b0 mov ebp esp
00ece4b2 cmp byte ptr [0x123ce43] 0
00ece4b9 push esi
00ece4ba mov esi ecx
00ece4bc je 0xece54d
00ece4c2 cmp byte ptr [ebp + 0x10] 0
00ece4c6 je 0xece4cf
00ece4c8 mov eax 0xb4
00ece4cd jmp 0xece4e2
00ece4cf mov al byte ptr [ebp + 0xc]
00ece4d2 not al
00ece4d4 movzx eax al
00ece4d7 shr eax 2
00ece4da and eax 4
00ece4dd or eax 0xb8
00ece4e2 mov ecx dword ptr [eax + esi]
00ece4e5 test ecx ecx
00ece4e7 jne 0xece4ed
00ece4e9 xor al al
00ece4eb jmp 0xece54f
00ece4ed mov eax dword ptr [0x126ac6c]
00ece4f2 push dword ptr [ebp + 8]
00ece4f5 mov edx dword ptr [eax]
00ece4f7 mov eax dword ptr [ecx + 4]
00ece4fa mov ecx dword ptr [edx]
00ece4fc push dword ptr [eax]
00ece4fe push edx
00ece4ff call dword ptr [ecx + 0x14]
00ece502 test eax eax
00ece504 jns 0xece54d
00ece506 lea eax [esi + 0xf]
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
