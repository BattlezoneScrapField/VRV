# IFace_GetString (0x9f990)

- Ticket: T-335
- RVA: `0x9f990` / VA: `0xe7f990`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 23 instructions
- Body SHA256: `84246bce89414d5672c120fca58283fa721a14af06f2e00ac5d6c5e2c00db8d3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x9f990.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9f990.txt`

<!-- procedure-contracts: 0x9f990 -->

## Observed static contract
- Direct callees observed: 0x3335b6 (FUN_011135b6), 0x3341ea (FUN_011141ea)
- Direct callers observed (17 total): 0xaff9b (FUN_00e8fea4), 0xaffae (FUN_00e8fea4), 0xaffc4 (FUN_00e8fea4), 0xb06a7 (FUN_00e90677), 0xb06ef (FUN_00e90677), 0xb0b7f (FUN_00e90b67), 0xb11af (FUN_00e90e04), 0xb1229 (FUN_00e90e04)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:5, call:3, pop:2, test:1, jne:1, jmp:1, cmp:1, jb:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x11135b6, 0xe7f9a8, 0xe7f9c7, 0x11141ea, 0xe7f9b7, 0x113395c

## Supported behavioral claims
This body a 23-instruction body over 58 retained bytes with 17 observed direct callers. Mnemonic profile: mov:6, push:5, call:3, pop:2, test:1, jne:1, jmp:1, cmp:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x3335b6 (FUN_011135b6), 0x3341ea (FUN_011141ea). Direct callers (sample): 0xaff9b (FUN_00e8fea4), 0xaffae (FUN_00e8fea4), 0xaffc4 (FUN_00e8fea4), 0xb06a7 (FUN_00e90677), 0xb06ef (FUN_00e90677), 0xb0b7f (FUN_00e90b67). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9f990; no runtime behavior is claimed.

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
00e7f990 push ebp
00e7f991 mov ebp esp
00e7f993 push ecx
00e7f994 mov ecx dword ptr [ebp + 8]
00e7f997 call 0x11135b6
00e7f99c test eax eax
00e7f99e jne 0xe7f9a8
00e7f9a0 mov eax dword ptr [ebp + 0xc]
00e7f9a3 mov byte ptr [eax] 0
00e7f9a6 jmp 0xe7f9c7
00e7f9a8 mov ecx eax
00e7f9aa call 0x11141ea
00e7f9af cmp dword ptr [eax + 0x14] 0x10
00e7f9b3 jb 0xe7f9b7
00e7f9b5 mov eax dword ptr [eax]
00e7f9b7 push eax
00e7f9b8 push dword ptr [ebp + 0x10]
00e7f9bb push dword ptr [ebp + 0xc]
00e7f9be call dword ptr [0x113395c]
00e7f9c4 add esp 0xc
00e7f9c7 pop ecx
00e7f9c8 pop ebp
00e7f9c9 ret
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
