# FUN_00ecb4a5 (0xeb4a5)

- Ticket: T-335
- RVA: `0xeb4a5` / VA: `0xecb4a5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 14 instructions
- Body SHA256: `b12c5665e7b1062b02963601504bc0815de7975169dd7cc68b1d30017d844eda`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xeb4a5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeb4a5.txt`

<!-- procedure-contracts: 0xeb4a5 -->

## Observed static contract
- Direct callees observed: 0xe91d0 (FUN_00ec91d0)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:2, call:1, xor:1, inc:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xec91d0

## Supported behavioral claims
This body a 14-instruction body over 37 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:2, call:1, xor:1, inc:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe91d0 (FUN_00ec91d0). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeb4a5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00ecb4a5 push ebp
00ecb4a6 mov ebp esp
00ecb4a8 push esi
00ecb4a9 push dword ptr [ebp + 0xc]
00ecb4ac mov esi ecx
00ecb4ae push dword ptr [ebp + 8]
00ecb4b1 call 0xec91d0
00ecb4b6 xor eax eax
00ecb4b8 inc eax
00ecb4b9 mov dword ptr [esi + 0x11c] eax
00ecb4bf mov dword ptr [esi + 0x12c] eax
00ecb4c5 pop esi
00ecb4c6 pop ebp
00ecb4c7 ret 8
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
