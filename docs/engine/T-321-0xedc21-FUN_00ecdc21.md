# FUN_00ecdc21 (0xedc21)

- Ticket: T-321
- RVA: `0xedc21` / VA: `0xecdc21`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 105 bytes, decoded 105 bytes, 26 instructions
- Body SHA256: `2df125da22cb1814d80be3a736683af874813eae186eb817a2d28ab91912cd97`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-321-0xedc21.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xedc21.txt`

<!-- procedure-contracts: 0xedc21 -->

## Observed static contract
- Direct callees observed: 0xf36fa (FUN_00ed36fa), 0xf3723 (FUN_00ed3723)
- Direct callers observed (12 total): 0x9f3fc (unnamed), 0xed416 (unnamed), 0xed835 (FUN_00ecd6b8), 0xfc46c (FUN_00edc418), 0x119870 (unnamed), 0x119bd7 (unnamed), 0x119ca2 (unnamed), 0x11db02 (unnamed)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: cmp:6, mov:5, je:5, jne:2, call:2, push:1, test:1, jmp:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xecdc88, 0xecdc42, 0xecdc88, 0xecdc88, 0xecdc88, 0xecdc7e, 0xed36fa, 0xecdc77

## Supported behavioral claims
This body a 26-instruction body over 105 retained bytes with 12 observed direct callers. Mnemonic profile: cmp:6, mov:5, je:5, jne:2, call:2, push:1, test:1, jmp:1. Branch census: {"calls_direct": 2, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xf36fa (FUN_00ed36fa), 0xf3723 (FUN_00ed3723). Direct callers (sample): 0x9f3fc (unnamed), 0xed416 (unnamed), 0xed835 (FUN_00ecd6b8), 0xfc46c (FUN_00edc418), 0x119870 (unnamed), 0x119bd7 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xedc21; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00ecdc21 push ecx
00ecdc22 mov eax dword ptr [0x12a2ec0]
00ecdc27 cmp byte ptr [eax + 0x8ca] 0
00ecdc2e je 0xecdc88
00ecdc30 cmp byte ptr [0x635524c] 0
00ecdc37 je 0xecdc42
00ecdc39 cmp byte ptr [eax + 0x8d1] 0
00ecdc40 jne 0xecdc88
00ecdc42 cmp dword ptr [0x126ab88] 0
00ecdc49 je 0xecdc88
00ecdc4b cmp dword ptr [0x126ab8c] 0
00ecdc52 jne 0xecdc88
00ecdc54 cmp byte ptr [0x188fe1f] 0
00ecdc5b je 0xecdc7e
00ecdc5d mov ecx dword ptr [0x629fecc]
00ecdc63 call 0xed36fa
00ecdc68 test eax eax
00ecdc6a je 0xecdc77
00ecdc6c mov dl 1
00ecdc6e mov ecx eax
00ecdc70 call 0xed3723
00ecdc75 jmp 0xecdc7e
00ecdc77 and dword ptr [0x629fecc] 0
00ecdc7e mov dword ptr [0x126ab8c] 1
00ecdc88 pop ecx
00ecdc89 ret
```

## Acceptance
The per-RVA result in [acceptance-t321.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t321.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-321` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
