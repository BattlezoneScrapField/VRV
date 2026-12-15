# FUN_00eccb73 (0xecb73)

- Ticket: T-330
- RVA: `0xecb73` / VA: `0xeccb73`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 125 bytes, decoded 125 bytes, 32 instructions
- Body SHA256: `4af346cfa9e598dcee8bace24281aecc7b1dccdbbb7605627ad04f851cf98600`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xecb73.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xecb73.txt`

<!-- procedure-contracts: 0xecb73 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0xcd23 (FUN_00decd23), 0xc0467 (FUN_00ea0467), 0xc0518 (FUN_00ea0518), 0x739be (__EH_epilog3)
- Direct callers observed (6 total): 0xeb2d7 (unnamed), 0xeba63 (unnamed), 0xec1fb (unnamed), 0xed123 (unnamed), 0xed17b (unnamed), 0xed2a2 (unnamed)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:13, push:6, call:6, pop:2, and:1, cmp:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0x111f630, 0xe539f5, 0xec6bc0, 0x1190a20, 0xeccbb0, 0xeccbe6, 0xdecd23, 0xea0467

## Supported behavioral claims
This body a 32-instruction body over 125 retained bytes with 6 observed direct callers. Mnemonic profile: mov:13, push:6, call:6, pop:2, and:1, cmp:1, jne:1, jmp:1. Branch census: {"calls_direct": 6, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0xcd23 (FUN_00decd23), 0xc0467 (FUN_00ea0467), 0xc0518 (FUN_00ea0518), 0x739be (__EH_epilog3). Direct callers (sample): 0xeb2d7 (unnamed), 0xeba63 (unnamed), 0xec1fb (unnamed), 0xed123 (unnamed), 0xed17b (unnamed), 0xed2a2 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xecb73; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00eccb73 push 4
00eccb75 mov eax 0x111f630
00eccb7a call 0xe539f5
00eccb7f mov esi ecx
00eccb81 mov dword ptr [ebp - 0x10] esi
00eccb84 push dword ptr [ebp + 0xc]
00eccb87 push dword ptr [ebp + 8]
00eccb8a call 0xec6bc0
00eccb8f and dword ptr [ebp - 4] 0
00eccb93 cmp dword ptr [ebp + 0xc] 0
00eccb97 mov dword ptr [esi] 0x1190a20
00eccb9d jne 0xeccbb0
00eccb9f push 0x13
00eccba1 pop eax
00eccba2 mov dword ptr [esi + 0x11c] eax
00eccba8 mov dword ptr [esi + 0x12c] eax
00eccbae jmp 0xeccbe6
00eccbb0 mov ecx esi
00eccbb2 mov dword ptr [esi + 0x11c] 1
00eccbbc mov dword ptr [esi + 0x12c] 5
00eccbc6 call 0xdecd23
00eccbcb mov ecx dword ptr [ebp + 0xc]
00eccbce push 4
00eccbd0 pop edx
00eccbd1 call 0xea0467
00eccbd6 push dword ptr [ebp + 8]
00eccbd9 mov ecx eax
00eccbdb mov dword ptr [esi + 0x9c] eax
00eccbe1 call 0xea0518
00eccbe6 mov eax esi
00eccbe8 call 0xe539be
00eccbed ret 8
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
