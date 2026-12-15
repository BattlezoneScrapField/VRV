# FUN_00e9fba4 (0xbfba4)

- Ticket: T-299
- RVA: `0xbfba4` / VA: `0xe9fba4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 51 bytes, decoded 51 bytes, 22 instructions
- Body SHA256: `6e1e24bfb3265f61cf4b4b455b2ab47cf0e39905e0ca8e17fffd76cd196b11c3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-299-0xbfba4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbfba4.txt`

<!-- procedure-contracts: 0xbfba4 -->

## Observed static contract
- Direct callees observed: 0xc3657 (FUN_00ea3657)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:6, pop:3, call:2, cmp:1, je:1, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe9fbc9, 0x1189230, 0xea3657

## Supported behavioral claims
This body a 22-instruction body over 51 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:6, pop:3, call:2, cmp:1, je:1, lea:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xc3657 (FUN_00ea3657). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbfba4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00e9fba4 push ebp
00e9fba5 mov ebp esp
00e9fba7 push esi
00e9fba8 mov esi dword ptr [ebp + 8]
00e9fbab push edi
00e9fbac mov edi ecx
00e9fbae cmp dword ptr [esi + 8] 0
00e9fbb2 je 0xe9fbc9
00e9fbb4 mov edx dword ptr [esi]
00e9fbb6 lea eax [edi + 0x170]
00e9fbbc push 0x1189230
00e9fbc1 push 4
00e9fbc3 push eax
00e9fbc4 mov ecx esi
00e9fbc6 call dword ptr [edx + 0x3c]
00e9fbc9 push esi
00e9fbca mov ecx edi
00e9fbcc call 0xea3657
00e9fbd1 pop edi
00e9fbd2 pop esi
00e9fbd3 pop ebp
00e9fbd4 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t299.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t299.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-299` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
