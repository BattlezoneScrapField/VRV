# FUN_00ec1dd5 (0xe1dd5)

- Ticket: T-337
- RVA: `0xe1dd5` / VA: `0xec1dd5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 68 bytes, decoded 68 bytes, 24 instructions
- Body SHA256: `79fc93b78b527316522f0dbc445d521e85a01fbfa86e6f56c04469907022497d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xe1dd5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe1dd5.txt`

<!-- procedure-contracts: 0xe1dd5 -->

## Observed static contract
- Direct callees observed: 0xa10e6 (FUN_00e810e6), 0x156c38 (FUN_00f36c38)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 4, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:8, je:3, call:3, test:2, cmp:2, pop:2, push:1, jne:1, ret:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xec1e0e, 0xec1e10, 0xec1df6, 0xe810e6, 0xec1e07, 0xf36c38

## Supported behavioral claims
This body a 24-instruction body over 68 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, je:3, call:3, test:2, cmp:2, pop:2, push:1, jne:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 4, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0xa10e6 (FUN_00e810e6), 0x156c38 (FUN_00f36c38). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe1dd5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00ec1dd5 push esi
00ec1dd6 mov esi ecx
00ec1dd8 mov ecx dword ptr [esi + 0x38]
00ec1ddb test ecx ecx
00ec1ddd je 0xec1e0e
00ec1ddf mov eax dword ptr [ecx]
00ec1de1 call dword ptr [eax + 0x18]
00ec1de4 test al al
00ec1de6 je 0xec1e10
00ec1de8 cmp byte ptr [esi + 0x44] 0
00ec1dec je 0xec1df6
00ec1dee mov ecx dword ptr [esi + 0x40]
00ec1df1 call 0xe810e6
00ec1df6 mov ecx dword ptr [esi + 0x34]
00ec1df9 cmp dword ptr [ecx + 0x440] 3
00ec1e00 jne 0xec1e07
00ec1e02 call 0xf36c38
00ec1e07 mov dword ptr [esi + 0x24] 3
00ec1e0e pop esi
00ec1e0f ret
00ec1e10 mov ecx dword ptr [esi + 0x38]
00ec1e13 pop esi
00ec1e14 mov eax dword ptr [ecx]
00ec1e16 jmp dword ptr [eax + 0x1c]
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
