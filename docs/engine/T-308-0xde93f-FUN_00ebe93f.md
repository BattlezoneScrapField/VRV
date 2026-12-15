# FUN_00ebe93f (0xde93f)

- Ticket: T-308
- RVA: `0xde93f` / VA: `0xebe93f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 62 bytes, decoded 62 bytes, 25 instructions
- Body SHA256: `57830d311be4d93a75085e527a305c12e9238e170615080ee4ddd83db2e43650`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-308-0xde93f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xde93f.txt`

<!-- procedure-contracts: 0xde93f -->

## Observed static contract
- Direct callees observed: 0xa16aa (FUN_00e816aa)
- Direct callers observed (2 total): 0xddb3c (FUN_00ebdb13), 0xddb98 (FUN_00ebdb6f)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, stosd:6, xor:3, lea:2, push:1, call:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe816aa, 0x118e5e8

## Supported behavioral claims
This body a 25-instruction body over 62 retained bytes with 2 observed direct callers. Mnemonic profile: mov:9, stosd:6, xor:3, lea:2, push:1, call:1, and:1, pop:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xa16aa (FUN_00e816aa). Direct callers (sample): 0xddb3c (FUN_00ebdb13), 0xddb98 (FUN_00ebdb6f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xde93f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00ebe93f push edi
00ebe940 call 0xe816aa
00ebe945 xor edx edx
00ebe947 mov dword ptr [ecx] 0x118e5e8
00ebe94d xor eax eax
00ebe94f mov dword ptr [ecx + 0x1c] edx
00ebe952 mov dword ptr [ecx + 0x20] 1
00ebe959 lea edi [ecx + 0x28]
00ebe95c mov dword ptr [ecx + 0x24] edx
00ebe95f stosd dword ptr es:[edi] eax
00ebe960 stosd dword ptr es:[edi] eax
00ebe961 stosd dword ptr es:[edi] eax
00ebe962 xor eax eax
00ebe964 and dword ptr [ecx + 0x3c] edx
00ebe967 lea edi [ecx + 0x40]
00ebe96a mov dword ptr [ecx + 0x34] edx
00ebe96d mov dword ptr [ecx + 0x38] edx
00ebe970 stosd dword ptr es:[edi] eax
00ebe971 stosd dword ptr es:[edi] eax
00ebe972 stosd dword ptr es:[edi] eax
00ebe973 mov eax ecx
00ebe975 mov dword ptr [ecx + 0x4c] edx
00ebe978 mov dword ptr [ecx + 0x50] edx
00ebe97b pop edi
00ebe97c ret
```

## Acceptance
The per-RVA result in [acceptance-t308.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t308.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-308` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
