# FUN_00e2cfd0 (0x4cfd0)

- Ticket: T-525
- RVA: `0x4cfd0` / VA: `0xe2cfd0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 91 bytes, decoded 91 bytes, 36 instructions
- Body SHA256: `a5d284b44c203e1af254fed854f5c47b4e4254c3432b23f7533ff78c293afc8c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-525-0x4cfd0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4cfd0.txt`

<!-- procedure-contracts: 0x4cfd0 -->

## Observed static contract
- Direct callees observed: 0x4cfd0 (FUN_00e2cfd0), 0x4cfd0 (FUN_00e2cfd0), 0x2ef960 (FUN_010cf960)
- Direct callers observed (3 total): 0x4cfee (FUN_00e2cfd0), 0x4cfff (FUN_00e2cfd0), 0x2b91da (FUN_01099100)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: push:11, mov:8, pop:4, test:3, call:3, je:2, and:1, jne:1, cmp:1, jbe:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe2cff3, 0xe2cfd0, 0xe2d004, 0xe2cfd0, 0xe2d022, 0xe2d022, 0x10cf960

## Supported behavioral claims
A 36-instruction body over 91 retained bytes with 3 observed direct callers. Mnemonic profile: push:11, mov:8, pop:4, test:3, call:3, je:2, and:1, jne:1, cmp:1, jbe:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x4cfd0 (FUN_00e2cfd0), 0x4cfd0 (FUN_00e2cfd0), 0x2ef960 (FUN_010cf960). Direct callers (sample): 0x4cfee (FUN_00e2cfd0), 0x4cfff (FUN_00e2cfd0), 0x2b91da (FUN_01099100). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4cfd0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00e2cfd0 push ebp
00e2cfd1 mov ebp esp
00e2cfd3 and esp 0xfffffff8
00e2cfd6 push ecx
00e2cfd7 push ebx
00e2cfd8 mov ebx dword ptr [ebp + 8]
00e2cfdb push esi
00e2cfdc mov esi ecx
00e2cfde push edi
00e2cfdf mov edi dword ptr [ebp + 0xc]
00e2cfe2 mov ecx dword ptr [esi + 0xf4]
00e2cfe8 test ecx ecx
00e2cfea je 0xe2cff3
00e2cfec push edi
00e2cfed push ebx
00e2cfee call 0xe2cfd0
00e2cff3 mov ecx dword ptr [esi + 0xf8]
00e2cff9 test ecx ecx
00e2cffb je 0xe2d004
00e2cffd push edi
00e2cffe push ebx
00e2cfff call 0xe2cfd0
00e2d004 test dword ptr [esi + 0x150] 0x400
00e2d00e jne 0xe2d022
00e2d010 cmp dword ptr [esi + 0x1e4] 0
00e2d017 jbe 0xe2d022
00e2d019 push edi
00e2d01a push ebx
00e2d01b mov ecx esi
00e2d01d call 0x10cf960
00e2d022 pop edi
00e2d023 pop esi
```

## Acceptance
The per-RVA result in [acceptance-t525.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t525.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-525` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
