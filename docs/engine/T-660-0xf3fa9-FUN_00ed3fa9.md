# FUN_00ed3fa9 (0xf3fa9)

- Ticket: T-660
- RVA: `0xf3fa9` / VA: `0xed3fa9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 28 instructions
- Body SHA256: `083e8f0159f2199bbcb4d10016a240b0a417bee8d170b7fccc5cd29e842ae1fb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-660-0xf3fa9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf3fa9.txt`

<!-- procedure-contracts: 0xf3fa9 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0xf40d4 (FUN_00ed3fe0)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 3, "returns": 2}`
- Mnemonic profile: mov:6, push:5, pop:4, cmp:3, ret:2, xor:2, jne:1, jbe:1, call:1, or:1, inc:1, jb:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xed3fb9, 0xed3fda, 0xed3fc4

## Supported behavioral claims
A 28-instruction body over 55 retained bytes with 1 observed direct caller. Mnemonic profile: mov:6, push:5, pop:4, cmp:3, ret:2, xor:2, jne:1, jbe:1, call:1, or:1, inc:1, jb:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 3, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0xf40d4 (FUN_00ed3fe0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf3fa9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00ed3fa9 push esi
00ed3faa mov esi ecx
00ed3fac cmp dword ptr [esi + 4] 0
00ed3fb0 jne 0xed3fb9
00ed3fb2 mov eax 0x800401f0
00ed3fb7 pop esi
00ed3fb8 ret
00ed3fb9 push ebx
00ed3fba push edi
00ed3fbb xor ebx ebx
00ed3fbd xor edi edi
00ed3fbf cmp dword ptr [esi + 0x10] ebx
00ed3fc2 jbe 0xed3fda
00ed3fc4 mov eax dword ptr [esi + 4]
00ed3fc7 push 0
00ed3fc9 mov ecx dword ptr [eax + ebx*4]
00ed3fcc push ecx
00ed3fcd mov edx dword ptr [ecx]
00ed3fcf call dword ptr [edx + 0x34]
00ed3fd2 or edi eax
00ed3fd4 inc ebx
00ed3fd5 cmp ebx dword ptr [esi + 0x10]
00ed3fd8 jb 0xed3fc4
00ed3fda mov eax edi
00ed3fdc pop edi
00ed3fdd pop ebx
00ed3fde pop esi
00ed3fdf ret
```

## Acceptance
The per-RVA result in [acceptance-t660.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t660.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-660` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
