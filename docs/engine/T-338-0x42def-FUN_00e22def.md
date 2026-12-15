# FUN_00e22def (0x42def)

- Ticket: T-338
- RVA: `0x42def` / VA: `0xe22def`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 95 bytes, decoded 95 bytes, 35 instructions
- Body SHA256: `9bcfa9794fc0611c8294013e2dfe5f27059153e3e5547df343e930469dbc4de7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x42def.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x42def.txt`

<!-- procedure-contracts: 0x42def -->

## Observed static contract
- Direct callees observed: 0x219bd7 (FUN_00ff9bd7), 0x219bd7 (FUN_00ff9bd7), 0x219bd7 (FUN_00ff9bd7)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:14, push:5, call:3, pop:3, xor:1, sub:1, sar:1, test:1, jle:1, inc:1, cmp:1, jl:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xe22e3d, 0xff9bd7, 0xff9bd7, 0xe22e10, 0xff9bd7

## Supported behavioral claims
This body a 35-instruction body over 95 retained bytes with 0 observed direct callers. Mnemonic profile: mov:14, push:5, call:3, pop:3, xor:1, sub:1, sar:1, test:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x219bd7 (FUN_00ff9bd7), 0x219bd7 (FUN_00ff9bd7), 0x219bd7 (FUN_00ff9bd7). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x42def; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00e22def push ebp
00e22df0 mov ebp esp
00e22df2 push ecx
00e22df3 push ebx
00e22df4 mov ebx ecx
00e22df6 xor ecx ecx
00e22df8 push edi
00e22df9 mov dword ptr [ebp - 4] ecx
00e22dfc mov edi dword ptr [ebx + 0x11c]
00e22e02 sub edi dword ptr [ebx + 0x118]
00e22e08 sar edi 3
00e22e0b test edi edi
00e22e0d jle 0xe22e3d
00e22e0f push esi
00e22e10 mov esi dword ptr [ebx + 0x118]
00e22e16 mov ecx dword ptr [esi + ecx*8]
00e22e19 call 0xff9bd7
00e22e1e mov ecx dword ptr [ebp - 4]
00e22e21 mov dword ptr [esi + ecx*8] eax
00e22e24 mov ecx dword ptr [esi + ecx*8 + 4]
00e22e28 call 0xff9bd7
00e22e2d mov ecx dword ptr [ebp - 4]
00e22e30 mov dword ptr [esi + ecx*8 + 4] eax
00e22e34 inc ecx
00e22e35 mov dword ptr [ebp - 4] ecx
00e22e38 cmp ecx edi
00e22e3a jl 0xe22e10
00e22e3c pop esi
00e22e3d mov ecx dword ptr [ebx + 8]
00e22e40 call 0xff9bd7
00e22e45 pop edi
00e22e46 mov dword ptr [ebx + 8] eax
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
