# FUN_00f9c5ae (0x1bc5ae)

- Ticket: T-584
- RVA: `0x1bc5ae` / VA: `0xf9c5ae`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 39 bytes, decoded 39 bytes, 15 instructions
- Body SHA256: `0efb5077e05e624ee6a4882800b57b88794d718c0291519f2dba3eb8e5203cdc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-584-0x1bc5ae.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bc5ae.txt`

<!-- procedure-contracts: 0x1bc5ae -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x1d8e3f (FUN_00fb8d1f), 0x1da4ee (FUN_00fba3e9), 0x1dba50 (FUN_00fbba1d)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:6, stosd:4, push:1, xor:1, lea:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
A 15-instruction body over 39 retained bytes. Mnemonic profile: mov:6, stosd:4, push:1, xor:1, lea:1, pop:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1d8e3f (FUN_00fb8d1f), 0x1da4ee (FUN_00fba3e9), 0x1dba50 (FUN_00fbba1d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1bc5ae; no runtime behavior is claimed.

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

## Disassembly excerpt (first 15 of 15 instructions)
```asm
00f9c5ae push edi
00f9c5af xor edx edx
00f9c5b1 mov dword ptr [ecx + 0xc] 0x7fffffff
00f9c5b8 mov dword ptr [ecx + 4] edx
00f9c5bb lea edi [ecx + 0x18]
00f9c5be mov dword ptr [ecx + 0x10] edx
00f9c5c1 mov eax 0xfbfbfbfb
00f9c5c6 mov dword ptr [ecx + 0x14] edx
00f9c5c9 stosd dword ptr es:[edi] eax
00f9c5ca stosd dword ptr es:[edi] eax
00f9c5cb stosd dword ptr es:[edi] eax
00f9c5cc stosd dword ptr es:[edi] eax
00f9c5cd mov byte ptr [ecx + 0xc8] dl
00f9c5d3 pop edi
00f9c5d4 ret
```

## Acceptance
The per-RVA result in [acceptance-t584.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t584.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-584` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
