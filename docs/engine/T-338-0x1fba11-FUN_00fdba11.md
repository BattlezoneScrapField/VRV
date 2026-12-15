# FUN_00fdba11 (0x1fba11)

- Ticket: T-338
- RVA: `0x1fba11` / VA: `0xfdba11`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 33 bytes, decoded 33 bytes, 7 instructions
- Body SHA256: `6c3509f0b542f76bd534d976fa2233b89b42de47fbac574eb33dde8964b8d6a5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1fba11.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fba11.txt`

<!-- procedure-contracts: 0x1fba11 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x1fe23d (FUN_00fde23a)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:4, xor:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
This body a 7-instruction body over 33 retained bytes with 1 observed direct callers. Mnemonic profile: mov:4, xor:1, and:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1fe23d (FUN_00fde23a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fba11; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 7 instructions)
```asm
00fdba11 xor eax eax
00fdba13 and dword ptr [ecx + 0x4bc] eax
00fdba19 mov byte ptr [ecx + 0x4cc] al
00fdba1f mov dword ptr [ecx + 0x4c8] eax
00fdba25 mov dword ptr [ecx + 0x4b0] eax
00fdba2b mov dword ptr [ecx + 0x4c0] eax
00fdba31 ret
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
