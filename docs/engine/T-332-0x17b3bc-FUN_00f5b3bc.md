# FUN_00f5b3bc (0x17b3bc)

- Ticket: T-332
- RVA: `0x17b3bc` / VA: `0xf5b3bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 24 instructions
- Body SHA256: `dc87137679d91c5cf53c091eaee3d850bebc785005c2b9510ec0097a4f6c8fa4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x17b3bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17b3bc.txt`

<!-- procedure-contracts: 0x17b3bc -->

## Observed static contract
- Direct callees observed: 0x179f13 (FUN_00f59f13), 0x13e098 (FUN_00f1e098)
- Direct callers observed (1 total): 0x20766 (FUN_00e00760)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1122d19, 0x123c034, 0x11a44c4, 0xf59f13, 0x119fd8c, 0xf1e098

## Supported behavioral claims
This body a 24-instruction body over 75 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x179f13 (FUN_00f59f13), 0x13e098 (FUN_00f1e098). Direct callers (sample): 0x20766 (FUN_00e00760). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x17b3bc; no runtime behavior is claimed.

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
00f5b3bc push ebp
00f5b3bd mov ebp esp
00f5b3bf push -1
00f5b3c1 push 0x1122d19
00f5b3c6 mov eax dword ptr fs:[0]
00f5b3cc push eax
00f5b3cd push esi
00f5b3ce mov eax dword ptr [0x123c034]
00f5b3d3 xor eax ebp
00f5b3d5 push eax
00f5b3d6 lea eax [ebp - 0xc]
00f5b3d9 mov dword ptr fs:[0] eax
00f5b3df mov esi ecx
00f5b3e1 mov dword ptr [esi] 0x11a44c4
00f5b3e7 call 0xf59f13
00f5b3ec mov ecx esi
00f5b3ee mov dword ptr [esi] 0x119fd8c
00f5b3f4 call 0xf1e098
00f5b3f9 mov ecx dword ptr [ebp - 0xc]
00f5b3fc mov dword ptr fs:[0] ecx
00f5b403 pop ecx
00f5b404 pop esi
00f5b405 leave
00f5b406 ret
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
