# FUN_0102bfea (0x24bfea)

- Ticket: T-317
- RVA: `0x24bfea` / VA: `0x102bfea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 17 instructions
- Body SHA256: `6be78105e3dafda949f5b591664fec51091bef61051d8a12075a5a9bdcf2277a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-317-0x24bfea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x24bfea.txt`

<!-- procedure-contracts: 0x24bfea -->

## Observed static contract
- Direct callees observed: 0x24b664 (FUN_0102b664)
- Direct callers observed (1 total): 0x250fd4 (FUN_01030edb)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:2, and:2, call:1, pop:1, inc:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x102b664

## Supported behavioral claims
This body a 17-instruction body over 61 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:2, and:2, call:1, pop:1, inc:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x24b664 (FUN_0102b664). Direct callers (sample): 0x250fd4 (FUN_01030edb). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x24bfea; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
0102bfea push esi
0102bfeb mov esi ecx
0102bfed push 0x7fffffff
0102bff2 mov edx dword ptr [esi + 8]
0102bff5 mov byte ptr [esi + 0x10] 1
0102bff9 mov eax dword ptr [edx + 0x734]
0102bfff mov dword ptr [esi + 0x14] eax
0102c002 mov dword ptr [edx + 0x734] 1
0102c00c mov ecx dword ptr [esi + 0x1c]
0102c00f call 0x102b664
0102c014 mov eax dword ptr [esi + 0x1c]
0102c017 and dword ptr [esi] 0
0102c01a and dword ptr [esi + 4] 0
0102c01e pop esi
0102c01f mov eax dword ptr [eax]
0102c021 inc dword ptr [eax + 0x1c]
0102c024 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t317.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t317.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-317` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
