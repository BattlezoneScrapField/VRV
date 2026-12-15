# FUN_00eadfcb (0xcdfcb)

- Ticket: T-338
- RVA: `0xcdfcb` / VA: `0xeadfcb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 21 instructions
- Body SHA256: `b8a03a349348b803004d17a204d0704e8e296e35b8989ba3186fc5c3ea9e170f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xcdfcb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcdfcb.txt`

<!-- procedure-contracts: 0xcdfcb -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 2}`
- Mnemonic profile: mov:8, pop:3, call:2, test:2, ret:2, push:1, jne:1, je:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeb37d, 0xeadfe3, 0xeadff8

## Supported behavioral claims
This body a 21-instruction body over 54 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, pop:3, call:2, test:2, ret:2, push:1, jne:1, je:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_indirect": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcdfcb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00eadfcb push esi
00eadfcc mov esi ecx
00eadfce mov ecx dword ptr [esi + 0x2c]
00eadfd1 call 0xdeb37d
00eadfd6 test eax eax
00eadfd8 jne 0xeadfe3
00eadfda mov dword ptr [esi + 0x34] 3
00eadfe1 pop esi
00eadfe2 ret
00eadfe3 mov ecx dword ptr [esi + 0x18]
00eadfe6 mov eax dword ptr [ecx]
00eadfe8 call dword ptr [eax + 0x18]
00eadfeb test al al
00eadfed je 0xeadff8
00eadfef mov dword ptr [esi + 0x34] 4
00eadff6 pop esi
00eadff7 ret
00eadff8 mov ecx dword ptr [esi + 0x18]
00eadffb pop esi
00eadffc mov eax dword ptr [ecx]
00eadffe jmp dword ptr [eax + 0x1c]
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
