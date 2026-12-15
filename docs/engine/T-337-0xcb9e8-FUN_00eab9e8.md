# FUN_00eab9e8 (0xcb9e8)

- Ticket: T-337
- RVA: `0xcb9e8` / VA: `0xeab9e8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 42 bytes, decoded 42 bytes, 17 instructions
- Body SHA256: `323151eeafcfd5bc73bd6ee32a28f0a652e5a6a0e3b0081f9029b15b14eb2342`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xcb9e8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcb9e8.txt`

<!-- procedure-contracts: 0xcb9e8 -->

## Observed static contract
- Direct callees observed: 0xcbac6 (FUN_00eabac6)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:6, call:2, test:2, pop:2, push:1, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xeabac6, 0xeaba09, 0xeaba09

## Supported behavioral claims
This body a 17-instruction body over 42 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, call:2, test:2, pop:2, push:1, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0xcbac6 (FUN_00eabac6). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcb9e8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00eab9e8 push esi
00eab9e9 mov esi ecx
00eab9eb call 0xeabac6
00eab9f0 mov ecx dword ptr [esi + 0x38]
00eab9f3 test ecx ecx
00eab9f5 je 0xeaba09
00eab9f7 mov eax dword ptr [ecx]
00eab9f9 call dword ptr [eax + 0x18]
00eab9fc test al al
00eab9fe jne 0xeaba09
00eaba00 mov ecx dword ptr [esi + 0x38]
00eaba03 pop esi
00eaba04 mov eax dword ptr [ecx]
00eaba06 jmp dword ptr [eax + 0x1c]
00eaba09 mov dword ptr [esi + 0x24] 3
00eaba10 pop esi
00eaba11 ret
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
