# FUN_00fceb03 (0x1eeb03)

- Ticket: T-335
- RVA: `0x1eeb03` / VA: `0xfceb03`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 32 bytes, decoded 32 bytes, 6 instructions
- Body SHA256: `feddd257af8dd8fdb405181b0e2211d059a2bdf0d4f594e4f83ea71e1dccb4a3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1eeb03.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eeb03.txt`

<!-- procedure-contracts: 0x1eeb03 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (89 total): 0xe2c3 (FUN_00dee29d), 0xe7a6 (FUN_00dee786), 0xeb28 (FUN_00deeb08), 0xf9df (FUN_00def9b9), 0xfb5f (FUN_00defb39), 0x18d87 (FUN_00df8d61), 0x18f17 (FUN_00df8ef7), 0x18fe9 (FUN_00df8fc9)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:3, movzx:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
This body a 6-instruction body over 32 retained bytes with 89 observed direct callers. Mnemonic profile: mov:3, movzx:1, and:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xe2c3 (FUN_00dee29d), 0xe7a6 (FUN_00dee786), 0xeb28 (FUN_00deeb08), 0xf9df (FUN_00def9b9), 0xfb5f (FUN_00defb39), 0x18d87 (FUN_00df8d61). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eeb03; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 6 instructions)
```asm
00fceb03 movzx edx word ptr [ecx + 0x380]
00fceb0a and dword ptr [ecx + 0x2e0] 0
00fceb11 mov eax dword ptr [edx*4 + 0xb690c30]
00fceb18 mov dword ptr [ecx + 4] eax
00fceb1b mov dword ptr [edx*4 + 0xb690c30] ecx
00fceb22 ret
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
