# FUN_00e3d1cd (0x5d1cd)

- Ticket: T-616
- RVA: `0x5d1cd` / VA: `0xe3d1cd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 57 bytes, decoded 57 bytes, 26 instructions
- Body SHA256: `579403eb2c4ec37ade63d2ad1aaf61d2118c25e69db2d9a63f670d36644e4310`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-616-0x5d1cd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5d1cd.txt`

<!-- procedure-contracts: 0x5d1cd -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x5d4fc (FUN_00e3d4b5), 0x5d59c (FUN_00e3d564)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, lea:2, inc:2, and:1, jns:1, dec:1, or:1, sub:1, call:1, test:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe3d1e7, 0x12593a8, 0xe3d203

## Supported behavioral claims
A 26-instruction body over 57 retained bytes with 2 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, lea:2, inc:2, and:1, jns:1, dec:1, or:1, sub:1, call:1, test:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x5d4fc (FUN_00e3d4b5), 0x5d59c (FUN_00e3d564). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5d1cd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00e3d1cd push esi
00e3d1ce lea esi [edx + 0x2000]
00e3d1d4 mov eax esi
00e3d1d6 push edi
00e3d1d7 mov edi ecx
00e3d1d9 and eax 0x80001fff
00e3d1de jns 0xe3d1e7
00e3d1e0 dec eax
00e3d1e1 or eax 0xffffe000
00e3d1e6 inc eax
00e3d1e7 sub esi eax
00e3d1e9 lea eax [esi + 1]
00e3d1ec push eax
00e3d1ed push dword ptr [edi]
00e3d1ef call dword ptr [0x12593a8]
00e3d1f5 pop ecx
00e3d1f6 pop ecx
00e3d1f7 test eax eax
00e3d1f9 je 0xe3d203
00e3d1fb mov dword ptr [edi] eax
00e3d1fd xor eax eax
00e3d1ff mov dword ptr [edi + 8] esi
00e3d202 inc eax
00e3d203 pop edi
00e3d204 pop esi
00e3d205 ret
```

## Acceptance
The per-RVA result in [acceptance-t616.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t616.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-616` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
