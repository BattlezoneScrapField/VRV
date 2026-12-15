# FUN_00ea94ef (0xc94ef)

- Ticket: T-338
- RVA: `0xc94ef` / VA: `0xea94ef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 25 instructions
- Body SHA256: `55e2e8cc918b90560bc4783f85a548040923e0eb05caca826e4653d35a75f8cf`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xc94ef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc94ef.txt`

<!-- procedure-contracts: 0xc94ef -->

## Observed static contract
- Direct callees observed: 0x156c38 (FUN_00f36c38), 0xe0866 (FUN_00ec0866)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:9, pop:4, push:3, call:3, test:1, je:1, cmp:1, jne:1, ret:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xea9527, 0xea9525, 0xf36c38, 0xec0866

## Supported behavioral claims
This body a 25-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, pop:4, push:3, call:3, test:1, je:1, cmp:1, jne:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0x156c38 (FUN_00f36c38), 0xe0866 (FUN_00ec0866). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc94ef; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00ea94ef push esi
00ea94f0 mov esi ecx
00ea94f2 mov ecx dword ptr [esi + 0x38]
00ea94f5 mov eax dword ptr [ecx]
00ea94f7 call dword ptr [eax + 0x18]
00ea94fa test al al
00ea94fc je 0xea9527
00ea94fe mov ecx dword ptr [esi + 0x34]
00ea9501 mov dword ptr [esi + 0x24] 3
00ea9508 cmp dword ptr [ecx + 0x440] 0x1b
00ea950f jne 0xea9525
00ea9511 call 0xf36c38
00ea9516 push ecx
00ea9517 mov ecx dword ptr [esi + 0x34]
00ea951a mov dl 1
00ea951c push 0x16
00ea951e call 0xec0866
00ea9523 pop ecx
00ea9524 pop ecx
00ea9525 pop esi
00ea9526 ret
00ea9527 mov ecx dword ptr [esi + 0x38]
00ea952a pop esi
00ea952b mov eax dword ptr [ecx]
00ea952d jmp dword ptr [eax + 0x1c]
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
