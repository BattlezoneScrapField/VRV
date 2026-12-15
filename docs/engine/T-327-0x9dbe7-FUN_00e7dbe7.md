# FUN_00e7dbe7 (0x9dbe7)

- Ticket: T-327
- RVA: `0x9dbe7` / VA: `0xe7dbe7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 106 bytes, decoded 106 bytes, 32 instructions
- Body SHA256: `a01069a8063f55bf53f761a86ebdb9e921835f809072a5106f0b7189e3a18115`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0x9dbe7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9dbe7.txt`

<!-- procedure-contracts: 0x9dbe7 -->

## Observed static contract
- Direct callees observed: 0x9cf20 (FUN_00e7cf20), 0x9d0b3 (FUN_00e7d0b3), 0x9d0ce (FUN_00e7d0ce), 0x32f78a (FUN_0110f78a), 0x32f7af (FUN_0110f7af)
- Direct callers observed (4 total): 0x9d3a9 (FUN_00e7d395), 0x9d889 (FUN_00e7d86e), 0x9db35 (FUN_00e7daba), 0x9dbd8 (FUN_00e7db42)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:10, mov:5, call:5, sub:3, je:2, pop:2, jne:1, jmp:1, lea:1, ret:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe7cf20, 0x1178744, 0xe7dc0c, 0xe7dc2b, 0xe7dc2e, 0xe7dc1f, 0xe7d0b3, 0xe7d0ce

## Supported behavioral claims
This body a 32-instruction body over 106 retained bytes with 4 observed direct callers. Mnemonic profile: push:10, mov:5, call:5, sub:3, je:2, pop:2, jne:1, jmp:1. Branch census: {"calls_direct": 5, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x9cf20 (FUN_00e7cf20), 0x9d0b3 (FUN_00e7d0b3), 0x9d0ce (FUN_00e7d0ce), 0x32f78a (FUN_0110f78a), 0x32f7af (FUN_0110f7af). Direct callers (sample): 0x9d3a9 (FUN_00e7d395), 0x9d889 (FUN_00e7d86e), 0x9db35 (FUN_00e7daba), 0x9dbd8 (FUN_00e7db42). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9dbe7; no runtime behavior is claimed.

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
00e7dbe7 push esi
00e7dbe8 mov esi ecx
00e7dbea push edi
00e7dbeb mov ecx dword ptr [esi + 0x168]
00e7dbf1 call 0xe7cf20
00e7dbf6 mov edi 0x1178744
00e7dbfb sub eax 0
00e7dbfe je 0xe7dc0c
00e7dc00 sub eax 1
00e7dc03 je 0xe7dc2b
00e7dc05 sub eax 1
00e7dc08 jne 0xe7dc2e
00e7dc0a jmp 0xe7dc1f
00e7dc0c mov ecx dword ptr [esi + 0x168]
00e7dc12 lea eax [ecx + 0x66c]
00e7dc18 push eax
00e7dc19 push edi
00e7dc1a call 0xe7d0b3
00e7dc1f mov ecx dword ptr [esi + 0x168]
00e7dc25 push edi
00e7dc26 call 0xe7d0ce
00e7dc2b pop edi
00e7dc2c pop esi
00e7dc2d ret
00e7dc2e push 7
00e7dc30 push 0x11ccfe4
00e7dc35 push 0xf0
00e7dc3a push 0x1178870
00e7dc3f call 0x110f78a
00e7dc44 add esp 0x10
00e7dc47 push 0x11faec8
00e7dc4c call 0x110f7af
```

## Acceptance
The per-RVA result in [acceptance-t327.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t327.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-327` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
