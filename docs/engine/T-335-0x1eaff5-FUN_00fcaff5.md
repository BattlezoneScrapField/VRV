# FUN_00fcaff5 (0x1eaff5)

- Ticket: T-335
- RVA: `0x1eaff5` / VA: `0xfcaff5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1097 bytes, decoded 1097 bytes, 294 instructions
- Body SHA256: `c2651223df73d2bf6a217cf08cedc197e54f67b17ef89ee52e129b95d2de58b8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1eaff5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eaff5.txt`

<!-- procedure-contracts: 0x1eaff5 -->

## Observed static contract
- Direct callees observed: 0x3335b6 (FUN_011135b6), 0x3341a8 (FUN_011141a8), 0x3335b6 (FUN_011135b6), 0x3341a8 (FUN_011141a8), 0x11e1f8 (FUN_00efe1f8), 0x70dd8 (FUN_00e50dd8), 0x11e1f8 (FUN_00efe1f8), 0x70dd8 (FUN_00e50dd8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 57, "calls_indirect": 4, "jumps_conditional": 12, "returns": 1}`
- Mnemonic profile: mov:95, push:73, call:61, pop:16, test:13, jne:7, xor:5, je:5, movzx:4, cmp:4, cmovne:2, inc:2
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11af0c8, 0x11135b6, 0x1185e00, 0x11141a8, 0x11af0e4, 0x11135b6, 0x11141a8, 0x1258a26

## Supported behavioral claims
This body a 294-instruction body over 1097 retained bytes with 0 observed direct callers. Mnemonic profile: mov:95, push:73, call:61, pop:16, test:13, jne:7, xor:5, je:5. Branch census: {"calls_direct": 57, "calls_indirect": 4, "jumps_conditional": 12, "returns": 1}. Resolved callees (sample): 0x3335b6 (FUN_011135b6), 0x3341a8 (FUN_011141a8), 0x3335b6 (FUN_011135b6), 0x3341a8 (FUN_011141a8), 0x11e1f8 (FUN_00efe1f8), 0x70dd8 (FUN_00e50dd8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eaff5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 294 instructions)
```asm
00fcaff5 push ebp
00fcaff6 mov ebp esp
00fcaff8 and esp 0xfffffff8
00fcaffb push ecx
00fcaffc push ebx
00fcaffd push esi
00fcaffe push edi
00fcafff mov ecx 0x11af0c8
00fcb004 call 0x11135b6
00fcb009 mov esi 0x1185e00
00fcb00e mov ecx eax
00fcb010 mov edx esi
00fcb012 call 0x11141a8
00fcb017 mov ecx 0x11af0e4
00fcb01c call 0x11135b6
00fcb021 mov edx esi
00fcb023 mov ecx eax
00fcb025 call 0x11141a8
00fcb02a mov bl byte ptr [0x1258a26]
00fcb030 xor ecx ecx
00fcb032 test bl bl
00fcb034 movzx eax bl
00fcb037 mov edi 0xe50c57
00fcb03c cmovne eax ecx
00fcb03f xor esi esi
00fcb041 inc esi
00fcb042 mov byte ptr [0x1258a26] al
00fcb047 push esi
00fcb048 push edi
00fcb049 mov ecx 0x11b5af8
00fcb04e call 0xefe1f8
00fcb053 push eax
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
