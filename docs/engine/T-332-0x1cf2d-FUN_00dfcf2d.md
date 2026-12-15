# FUN_00dfcf2d (0x1cf2d)

- Ticket: T-332
- RVA: `0x1cf2d` / VA: `0xdfcf2d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 24 instructions
- Body SHA256: `9323c6da168be33d8952a1d55dd4feb1d2eb5a547bda299c799759a071aa2559`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x1cf2d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cf2d.txt`

<!-- procedure-contracts: 0x1cf2d -->

## Observed static contract
- Direct callees observed: 0x1cf2d (FUN_00dfcf2d), 0xb26e (FUN_00deb26e)
- Direct callers observed (2 total): 0x1ce5a (FUN_00dfce2a), 0x1cf45 (FUN_00dfcf2d)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:6, mov:6, pop:5, cmp:2, call:2, jne:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdfcf5e, 0xdfcf2d, 0xdeb26e, 0xdfcf3d

## Supported behavioral claims
This body a 24-instruction body over 55 retained bytes with 2 observed direct callers. Mnemonic profile: push:6, mov:6, pop:5, cmp:2, call:2, jne:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x1cf2d (FUN_00dfcf2d), 0xb26e (FUN_00deb26e). Direct callers (sample): 0x1ce5a (FUN_00dfce2a), 0x1cf45 (FUN_00dfcf2d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cf2d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00dfcf2d push ebp
00dfcf2e mov ebp esp
00dfcf30 push esi
00dfcf31 push edi
00dfcf32 mov edi dword ptr [ebp + 8]
00dfcf35 mov esi edi
00dfcf37 cmp byte ptr [edi + 0xd] 0
00dfcf3b jne 0xdfcf5e
00dfcf3d push dword ptr [esi + 8]
00dfcf40 mov ecx 0x1503fd4
00dfcf45 call 0xdfcf2d
00dfcf4a mov esi dword ptr [esi]
00dfcf4c push 0x14
00dfcf4e push edi
00dfcf4f call 0xdeb26e
00dfcf54 cmp byte ptr [esi + 0xd] 0
00dfcf58 mov edi esi
00dfcf5a pop ecx
00dfcf5b pop ecx
00dfcf5c je 0xdfcf3d
00dfcf5e pop edi
00dfcf5f pop esi
00dfcf60 pop ebp
00dfcf61 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
