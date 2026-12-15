# FUN_00e89adc (0xa9adc)

- Ticket: T-338
- RVA: `0xa9adc` / VA: `0xe89adc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 48 bytes, decoded 48 bytes, 20 instructions
- Body SHA256: `2d9e2650607d09470579bdf062fa1e755576430de3e3ff4dcaddb80457fb2fee`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xa9adc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xa9adc.txt`

<!-- procedure-contracts: 0xa9adc -->

## Observed static contract
- Direct callees observed: 0xe72a7 (FUN_00ec72a7)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:6, pop:3, call:2, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1185e00, 0xec72a7

## Supported behavioral claims
This body a 20-instruction body over 48 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:6, pop:3, call:2, lea:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0xe72a7 (FUN_00ec72a7). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xa9adc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00e89adc push ebp
00e89add mov ebp esp
00e89adf push esi
00e89ae0 mov esi dword ptr [ebp + 8]
00e89ae3 push edi
00e89ae4 mov edi ecx
00e89ae6 mov ecx esi
00e89ae8 push 0x1185e00
00e89aed mov edx dword ptr [esi]
00e89aef push 1
00e89af1 lea eax [edi + 0x158]
00e89af7 push eax
00e89af8 call dword ptr [edx + 0xa4]
00e89afe push esi
00e89aff mov ecx edi
00e89b01 call 0xec72a7
00e89b06 pop edi
00e89b07 pop esi
00e89b08 pop ebp
00e89b09 ret 4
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
