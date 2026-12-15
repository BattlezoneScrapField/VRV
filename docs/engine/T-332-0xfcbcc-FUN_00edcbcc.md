# FUN_00edcbcc (0xfcbcc)

- Ticket: T-332
- RVA: `0xfcbcc` / VA: `0xedcbcc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 263 bytes, decoded 263 bytes, 73 instructions
- Body SHA256: `ae0a7eb7f8ae49c13fa17e729d494747bd0d848c71b695dd57aea8f89c2ff224`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xfcbcc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfcbcc.txt`

<!-- procedure-contracts: 0xfcbcc -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x9f8b3 (IFace_ClearListBox), 0x318e2d (FUN_010f8e2d), 0x3189c8 (FUN_010f89c8), 0x318d70 (FUN_010f8d70), 0x120ed (FUN_00df20ed), 0x21cf5e (FUN_00ffcf5e), 0x739d3 (FUN_00e539d3)
- Direct callers observed (2 total): 0x121458 (unnamed), 0x123d06 (FUN_00f0368d)
- Branch census: `{"calls_direct": 8, "calls_indirect": 4, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:24, push:17, call:12, lea:5, cmp:3, je:2, jb:2, add:2, pop:1, test:1, xor:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 13
- Image immediates referenced: 0x111f9f0, 0xe53a29, 0x11932a0, 0xe7f8b3, 0x10f8e2d, 0xedccb1, 0xedcc97, 0xedcc94

## Supported behavioral claims
This body a 73-instruction body over 263 retained bytes with 2 observed direct callers. Mnemonic profile: mov:24, push:17, call:12, lea:5, cmp:3, je:2, jb:2, add:2. Branch census: {"calls_direct": 8, "calls_indirect": 4, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x9f8b3 (IFace_ClearListBox), 0x318e2d (FUN_010f8e2d), 0x3189c8 (FUN_010f89c8), 0x318d70 (FUN_010f8d70), 0x120ed (FUN_00df20ed). Direct callers (sample): 0x121458 (unnamed), 0x123d06 (FUN_00f0368d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfcbcc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 73 instructions)
```asm
00edcbcc push 0x22c
00edcbd1 mov eax 0x111f9f0
00edcbd6 call 0xe53a29
00edcbdb mov esi 0x11932a0
00edcbe0 push esi
00edcbe1 call 0xe7f8b3
00edcbe6 pop ecx
00edcbe7 mov ecx esi
00edcbe9 call 0x10f8e2d
00edcbee mov edi eax
00edcbf0 test edi edi
00edcbf2 je 0xedccb1
00edcbf8 xor ebx ebx
00edcbfa mov dword ptr [ebp - 0x21c] 0xf
00edcc04 mov dword ptr [ebp - 0x220] ebx
00edcc0a mov byte ptr [ebp - 0x230] bl
00edcc10 mov dword ptr [ebp - 4] ebx
00edcc13 mov esi dword ptr [0x14b854c]
00edcc19 mov eax dword ptr [0x14b8550]
00edcc1e mov byte ptr [ebp - 0x234] 1
00edcc25 jmp 0xedcc97
00edcc27 cmp byte ptr [esi + 0x18] 0
00edcc2b je 0xedcc94
00edcc2d cmp dword ptr [esi + 0x14] 8
00edcc31 mov eax esi
00edcc33 jb 0xedcc37
00edcc35 mov eax dword ptr [esi]
00edcc37 push -1
00edcc39 push eax
00edcc3a lea eax [ebp - 0x218]
00edcc40 push 0x104
00edcc45 push eax
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
