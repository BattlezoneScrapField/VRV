# FUN_00dec1c1 (0xc1c1)

- Ticket: T-335
- RVA: `0xc1c1` / VA: `0xdec1c1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 31 bytes, decoded 31 bytes, 12 instructions
- Body SHA256: `55b0d4cbf027edd31c4b338ab7eee7dce43719faf462a4e3aca0da3d964afcbe`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xc1c1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc1c1.txt`

<!-- procedure-contracts: 0xc1c1 -->

## Observed static contract
- Direct callees observed: 0xc848 (operator=)
- Direct callers observed (25 total): 0xff29 (FUN_00deff1f), 0xff3a (FUN_00deff1f), 0x3e397 (FUN_00e1e375), 0x3e3ba (FUN_00e1e375), 0x3e3f5 (FUN_00e1e375), 0x3e403 (FUN_00e1e375), 0x3e446 (FUN_00e1e375), 0x3e46d (FUN_00e1e375)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:2, and:2, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdec848

## Supported behavioral claims
This body a 12-instruction body over 31 retained bytes with 25 observed direct callers. Mnemonic profile: mov:5, push:2, and:2, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xc848 (operator=). Direct callers (sample): 0xff29 (FUN_00deff1f), 0xff3a (FUN_00deff1f), 0x3e397 (FUN_00e1e375), 0x3e3ba (FUN_00e1e375), 0x3e3f5 (FUN_00e1e375), 0x3e403 (FUN_00e1e375). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc1c1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00dec1c1 push ebp
00dec1c2 mov ebp esp
00dec1c4 mov edx dword ptr [ebp + 8]
00dec1c7 and dword ptr [ecx] 0
00dec1ca and dword ptr [ecx + 4] 0
00dec1ce push edx
00dec1cf call 0xdec848
00dec1d4 mov eax dword ptr [edx + 8]
00dec1d7 mov dword ptr [ecx + 8] eax
00dec1da mov eax ecx
00dec1dc pop ebp
00dec1dd ret 4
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
