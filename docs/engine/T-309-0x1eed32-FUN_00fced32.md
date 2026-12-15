# FUN_00fced32 (0x1eed32)

- Ticket: T-309
- RVA: `0x1eed32` / VA: `0xfced32`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 426 bytes, decoded 426 bytes, 136 instructions
- Body SHA256: `6fc21b7d546a23fab5259a9604823785bc2ad14080f03ea78438d1a34c4e5ec9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-309-0x1eed32.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eed32.txt`

<!-- procedure-contracts: 0x1eed32 -->

## Observed static contract
- Direct callees observed: 0x2b76d0 (FUN_010976d0), 0x2b7760 (FUN_01097760), 0x2b6bc0 (FUN_01096bc0), 0x2b6bc0 (FUN_01096bc0), 0x2b75e0 (FUN_010975e0)
- Direct callers observed (9 total): 0x2155c (CopyFrom), 0x21931 (CopyFrom), 0x1efa50 (FUN_00fcfa44), 0x21133c (FUN_00ff1331), 0x222d10 (FUN_01002d05), 0x222e2f (FUN_01002e24), 0x222f7a (CopyFrom), 0x223762 (CopyFrom)
- Branch census: `{"calls_direct": 5, "calls_indirect": 7, "jumps_conditional": 11, "returns": 1}`
- Mnemonic profile: mov:44, push:14, call:12, test:9, je:9, movups:8, xor:6, and:5, lea:4, pop:4, shr:3, movzx:3
- SSE/FPU mnemonics: none
- Stack memory operands: 12
- Image immediates referenced: 0x10976d0, 0x1097760, 0xfcee29, 0xfcee18, 0x1096bc0, 0xfcee29, 0x1096bc0, 0xfcee6f

## Supported behavioral claims
This body a 136-instruction body over 426 retained bytes with 9 observed direct callers. Mnemonic profile: mov:44, push:14, call:12, test:9, je:9, movups:8, xor:6, and:5. Branch census: {"calls_direct": 5, "calls_indirect": 7, "jumps_conditional": 11, "returns": 1}. Resolved callees (sample): 0x2b76d0 (FUN_010976d0), 0x2b7760 (FUN_01097760), 0x2b6bc0 (FUN_01096bc0), 0x2b6bc0 (FUN_01096bc0), 0x2b75e0 (FUN_010975e0). Direct callers (sample): 0x2155c (CopyFrom), 0x21931 (CopyFrom), 0x1efa50 (FUN_00fcfa44), 0x21133c (FUN_00ff1331), 0x222d10 (FUN_01002d05), 0x222e2f (FUN_01002e24). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eed32; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 136 instructions)
```asm
00fced32 push ebp
00fced33 mov ebp esp
00fced35 and esp 0xfffffff8
00fced38 push ecx
00fced39 push ecx
00fced3a push esi
00fced3b mov esi dword ptr [ebp + 8]
00fced3e push edi
00fced3f mov edi ecx
00fced41 mov dword ptr [esp + 0xc] edi
00fced45 movups xmm0 xmmword ptr [esi + 0x50]
00fced49 lea eax [esi + 0xe0]
00fced4f push eax
00fced50 movups xmmword ptr [edi + 0x50] xmm0
00fced54 lea eax [esi + 0xd0]
00fced5a movups xmm0 xmmword ptr [esi + 0x60]
00fced5e movups xmmword ptr [edi + 0x60] xmm0
00fced62 movups xmm0 xmmword ptr [esi + 0x70]
00fced66 movups xmmword ptr [edi + 0x70] xmm0
00fced6a movups xmm0 xmmword ptr [esi + 0x80]
00fced71 push eax
00fced72 movups xmmword ptr [edi + 0x80] xmm0
00fced79 call 0x10976d0
00fced7e lea eax [esi + 0x13c]
00fced84 mov ecx edi
00fced86 push eax
00fced87 lea eax [esi + 0x130]
00fced8d push eax
00fced8e call 0x1097760
00fced93 mov edx dword ptr [ebp + 8]
00fced96 add esi 0x100
00fced9c add edi 0x100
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
