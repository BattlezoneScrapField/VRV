# FUN_00eac9cc (0xcc9cc)

- Ticket: T-338
- RVA: `0xcc9cc` / VA: `0xeac9cc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 18 instructions
- Body SHA256: `453d76fdd942e4c3d4bfd1935066fe05118d351afd7b20c89fe8609371292d4a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xcc9cc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcc9cc.txt`

<!-- procedure-contracts: 0xcc9cc -->

## Observed static contract
- Direct callees observed: 0xc384c (FUN_00ea384c)
- Direct callers observed (1 total): 0xcce7c (FUN_00eace2e)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:5, movss:1, call:1, and:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 3
- Image immediates referenced: 0x11fd544, 0xea384c, 0x118ba60

## Supported behavioral claims
This body a 18-instruction body over 69 retained bytes with 1 observed direct callers. Mnemonic profile: mov:7, push:5, movss:1, call:1, and:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xc384c (FUN_00ea384c). Direct callers (sample): 0xcce7c (FUN_00eace2e). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xcc9cc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00eac9cc push ebp
00eac9cd mov ebp esp
00eac9cf push ecx
00eac9d0 movss xmm3 dword ptr [0x11fd544]
00eac9d8 push esi
00eac9d9 push dword ptr [ebp + 0xc]
00eac9dc mov esi ecx
00eac9de push dword ptr [ebp + 8]
00eac9e1 mov dword ptr [ebp - 4] esi
00eac9e4 call 0xea384c
00eac9e9 and dword ptr [esi + 0xd4] 0
00eac9f0 mov eax esi
00eac9f2 mov dword ptr [esi] 0x118ba60
00eac9f8 mov dword ptr [esi + 0x110] 0x40a00000
00eaca02 mov dword ptr [esi + 0x108] 0x3f800000
00eaca0c pop esi
00eaca0d leave
00eaca0e ret 8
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
