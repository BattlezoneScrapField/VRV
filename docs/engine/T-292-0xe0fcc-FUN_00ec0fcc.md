# FUN_00ec0fcc (0xe0fcc)

- Ticket: T-292
- RVA: `0xe0fcc` / VA: `0xec0fcc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 63 bytes, decoded 63 bytes, 20 instructions
- Body SHA256: `dc3d64e50d4459656cd7c009acc23528f8339a2324c1188f5ddee6545b03fbb5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-292-0xe0fcc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe0fcc.txt`

<!-- procedure-contracts: 0xe0fcc -->

## Observed static contract
- Direct callees observed: 0x219bd7 (FUN_00ff9bd7), 0x219bd7 (FUN_00ff9bd7)
- Direct callers observed (3 total): 0xca7bb (FUN_00eaa79a), 0xe05ed (FUN_00ec059d), 0xeac4b (FUN_00ecac40)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:7, push:2, call:2, pop:2, xor:2, cmp:1, cmova:1, shl:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xff9bd7, 0xff9bd7

## Supported behavioral claims
This body a 20-instruction body over 63 retained bytes with 3 observed direct callers. Mnemonic profile: mov:7, push:2, call:2, pop:2, xor:2, cmp:1, cmova:1, shl:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x219bd7 (FUN_00ff9bd7), 0x219bd7 (FUN_00ff9bd7). Direct callers (sample): 0xca7bb (FUN_00eaa79a), 0xe05ed (FUN_00ec059d), 0xeac4b (FUN_00ecac40). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe0fcc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00ec0fcc push esi
00ec0fcd mov esi ecx
00ec0fcf mov ecx dword ptr [esi + 0x2c]
00ec0fd2 call 0xff9bd7
00ec0fd7 mov ecx dword ptr [esi + 0x3c]
00ec0fda mov dword ptr [esi + 0x2c] eax
00ec0fdd call 0xff9bd7
00ec0fe2 mov ecx dword ptr [esi + 0x34]
00ec0fe5 mov dword ptr [esi + 0x3c] eax
00ec0fe8 mov eax dword ptr [esi + 0x1c]
00ec0feb push 3
00ec0fed pop edx
00ec0fee cmp eax edx
00ec0ff0 pop esi
00ec0ff1 cmova eax edx
00ec0ff4 shl eax 6
00ec0ff7 xor eax dword ptr [ecx + 0x46c]
00ec0ffd and eax 0xc0
00ec1002 xor dword ptr [ecx + 0x46c] eax
00ec1008 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t292.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t292.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-292` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
