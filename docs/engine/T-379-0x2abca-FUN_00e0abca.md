# FUN_00e0abca (0x2abca)

- Ticket: T-379
- RVA: `0x2abca` / VA: `0xe0abca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 214 bytes, decoded 214 bytes, 68 instructions
- Body SHA256: `e042d4407a30b41d77bddc919ed21b362ccd6dae90df88c46b42f17496006da9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-379-0x2abca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2abca.txt`

<!-- procedure-contracts: 0x2abca -->

## Observed static contract
- Direct callees observed: 0x29236b (FUN_0107236b), 0x2923a2 (FUN_010723a2), 0x292572 (FUN_01072572), 0x2924d2 (FUN_010724d2), 0x2924d2 (FUN_010724d2), 0x2924d2 (FUN_010724d2), 0x2924d2 (FUN_010724d2), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 8, "calls_indirect": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:25, mov:14, call:10, lea:8, pop:3, sub:1, test:1, je:1, xor:1, movzx:1, add:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 11
- Image immediates referenced: 0x107236b, 0x10723a2, 0xe0ac32, 0x1072572, 0x113366c, 0x10724d2, 0x1185e58, 0x11b2e74

## Supported behavioral claims
This body a 68-instruction body over 214 retained bytes with 0 observed direct callers. Mnemonic profile: push:25, mov:14, call:10, lea:8, pop:3, sub:1, test:1, je:1, xor:1, movzx:1, add:1, leave:1. Branch census: {"calls_direct": 8, "calls_indirect": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x29236b (FUN_0107236b), 0x2923a2 (FUN_010723a2), 0x292572 (FUN_01072572), 0x2924d2 (FUN_010724d2), 0x2924d2 (FUN_010724d2), 0x2924d2 (FUN_010724d2). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2abca; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 68 instructions)
```asm
00e0abca push ebp
00e0abcb mov ebp esp
00e0abcd mov eax dword ptr [ebp + 8]
00e0abd0 lea ecx [ebp - 0x14]
00e0abd3 sub esp 0x14
00e0abd6 push ebx
00e0abd7 push eax
00e0abd8 call 0x107236b
00e0abdd lea ecx [ebp - 0x14]
00e0abe0 call 0x10723a2
00e0abe5 mov ebx dword ptr [ebp + 0xc]
00e0abe8 test al al
00e0abea je 0xe0ac32
00e0abec push esi
00e0abed push edi
00e0abee mov edi dword ptr [0x12a21a0]
00e0abf4 lea ecx [ebp - 0x14]
00e0abf7 lea eax [edi + 0x63c]
00e0abfd push eax
00e0abfe call 0x1072572
00e0ac03 push ebx
00e0ac04 call dword ptr [0x113366c]
00e0ac0a mov word ptr [ebp - 0x12] ax
00e0ac0e mov eax dword ptr [edi + 0x1c]
00e0ac11 mov word ptr [ebp - 4] bx
00e0ac15 mov esi dword ptr [eax]
00e0ac17 xor eax eax
00e0ac19 push eax
00e0ac1a push eax
00e0ac1b push ebx
00e0ac1c push ecx
00e0ac1d push eax
```

## Acceptance
The per-RVA result in [acceptance-t379.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t379.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-379` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
