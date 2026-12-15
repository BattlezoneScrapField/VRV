# FUN_00e1bbc9 (0x3bbc9)

- Ticket: T-337
- RVA: `0x3bbc9` / VA: `0xe1bbc9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 26 bytes, decoded 26 bytes, 9 instructions
- Body SHA256: `20712726927d3a8f8b6871b6022befdce2bef63f2314f489892f08c6b20dc72c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x3bbc9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3bbc9.txt`

<!-- procedure-contracts: 0x3bbc9 -->

## Observed static contract
- Direct callees observed: 0x3bbe3 (FUN_00e1bbe3)
- Direct callers observed (1 total): 0x3baa7 (FUN_00e1ba88)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe1bbe3

## Supported behavioral claims
This body a 9-instruction body over 26 retained bytes with 1 observed direct callers. Mnemonic profile: mov:5, push:1, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x3bbe3 (FUN_00e1bbe3). Direct callers (sample): 0x3baa7 (FUN_00e1ba88). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3bbc9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00e1bbc9 push ebp
00e1bbca mov ebp esp
00e1bbcc call 0xe1bbe3
00e1bbd1 mov ecx dword ptr [ebp + 8]
00e1bbd4 mov word ptr [eax + 0xc] 0
00e1bbda mov ecx dword ptr [ecx]
00e1bbdc mov dword ptr [eax + 0x10] ecx
00e1bbdf pop ebp
00e1bbe0 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
