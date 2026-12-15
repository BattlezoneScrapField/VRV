# FUN_00fce6f1 (0x1ee6f1)

- Ticket: T-309
- RVA: `0x1ee6f1` / VA: `0xfce6f1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 63 bytes, decoded 63 bytes, 23 instructions
- Body SHA256: `0312a564336d58ad5df6073635fe2606bf676d41acbbe6da7e4d630f0c5313d7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-309-0x1ee6f1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ee6f1.txt`

<!-- procedure-contracts: 0x1ee6f1 -->

## Observed static contract
- Direct callees observed: 0x2b7760 (FUN_01097760), 0x2b76d0 (FUN_010976d0), 0x1ef1a6 (FUN_00fcf1a6)
- Direct callers observed (12 total): 0x1aef5 (FUN_00dfaeba), 0x1c161 (FUN_00dfc0f4), 0x2105d (FUN_00e01001), 0x214fd (FUN_00e01460), 0x218d2 (FUN_00e0184d), 0x1eff3e (FUN_00fcfda3), 0x21144f (FUN_00ff13d3), 0x221e21 (FUN_01001dfc)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:6, call:3, add:2, pop:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfce721, 0x1097760, 0x10976d0, 0xfcf1a6

## Supported behavioral claims
This body a 23-instruction body over 63 retained bytes with 12 observed direct callers. Mnemonic profile: push:7, mov:6, call:3, add:2, pop:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x2b7760 (FUN_01097760), 0x2b76d0 (FUN_010976d0), 0x1ef1a6 (FUN_00fcf1a6). Direct callers (sample): 0x1aef5 (FUN_00dfaeba), 0x1c161 (FUN_00dfc0f4), 0x2105d (FUN_00e01001), 0x214fd (FUN_00e01460), 0x218d2 (FUN_00e0184d), 0x1eff3e (FUN_00fcfda3). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ee6f1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00fce6f1 push ebp
00fce6f2 mov ebp esp
00fce6f4 push esi
00fce6f5 mov esi ecx
00fce6f7 mov eax dword ptr [esi + 0x150]
00fce6fd test eax eax
00fce6ff je 0xfce721
00fce701 add eax 0x13c
00fce706 push eax
00fce707 push eax
00fce708 call 0x1097760
00fce70d mov eax dword ptr [esi + 0x150]
00fce713 mov ecx esi
00fce715 add eax 0xe0
00fce71a push eax
00fce71b push eax
00fce71c call 0x10976d0
00fce721 push dword ptr [ebp + 8]
00fce724 mov ecx esi
00fce726 call 0xfcf1a6
00fce72b pop esi
00fce72c pop ebp
00fce72d ret 4
```

## Acceptance
The per-RVA result in [acceptance-t309.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t309.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-309` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
