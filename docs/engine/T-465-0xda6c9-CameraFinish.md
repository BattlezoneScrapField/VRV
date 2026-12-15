# CameraFinish (0xda6c9)

- Ticket: T-465
- RVA: `0xda6c9` / VA: `0xeba6c9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 14 instructions
- Body SHA256: `037c7a354fae674fcb766e261091abc990281fe50791370f3a244591fac9c470`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-465-0xda6c9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xda6c9.txt`

<!-- procedure-contracts: 0xda6c9 -->

## Observed static contract
- Direct callees observed: 0x1175c4 (FUN_00ef75c4)
- Direct callers observed (3 total): 0xb0d00 (FUN_00e90cd5), 0xb0d37 (FUN_00e90cd5), 0xb0d66 (FUN_00e90cd5)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:6, xor:2, cmp:1, jne:1, push:1, pop:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123d730, 0xeba700, 0xef75c4, 0x124861c

## Supported behavioral claims
This body a 14-instruction body over 58 retained bytes with 3 observed direct callers. Mnemonic profile: mov:6, xor:2, cmp:1, jne:1, push:1, pop:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1175c4 (FUN_00ef75c4). Direct callers (sample): 0xb0d00 (FUN_00e90cd5), 0xb0d37 (FUN_00e90cd5), 0xb0d66 (FUN_00e90cd5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xda6c9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00eba6c9 cmp dword ptr [0x123d730] 0
00eba6d0 jne 0xeba700
00eba6d2 push 6
00eba6d4 xor dl dl
00eba6d6 pop ecx
00eba6d7 call 0xef75c4
00eba6dc xor ecx ecx
00eba6de mov dword ptr [0x124861c] 1
00eba6e8 mov byte ptr [0x188fe1c] cl
00eba6ee mov dword ptr [0x188fe6c] ecx
00eba6f4 mov byte ptr [0x188fe1d] cl
00eba6fa mov byte ptr [0x1263dd6] cl
00eba700 mov al 1
00eba702 ret
```

## Acceptance
The per-RVA result in [acceptance-t465.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t465.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-465` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
