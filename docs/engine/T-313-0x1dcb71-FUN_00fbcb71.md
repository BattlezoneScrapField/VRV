# FUN_00fbcb71 (0x1dcb71)

- Ticket: T-313
- RVA: `0x1dcb71` / VA: `0xfbcb71`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 126 bytes, decoded 126 bytes, 42 instructions
- Body SHA256: `cee16c8bb85ef3d98089457cc2e8246e9eba9741a8d99ea2f87acef94cc929e1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-313-0x1dcb71.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dcb71.txt`

<!-- procedure-contracts: 0x1dcb71 -->

## Observed static contract
- Direct callees observed: 0x1e0a38 (FUN_00fc0a38)
- Direct callers observed (1 total): 0x21c540 (FUN_00ffb9ad)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:17, push:5, add:4, pop:4, sub:2, cmp:2, and:1, xor:1, jle:1, call:1, jne:1, inc:1
- SSE/FPU mnemonics: none
- Stack memory operands: 10
- Image immediates referenced: 0x123d730, 0xfbcbe8, 0xfc0a38, 0xfbcba9, 0xfbcb9e

## Supported behavioral claims
This body a 42-instruction body over 126 retained bytes with 1 observed direct callers. Mnemonic profile: mov:17, push:5, add:4, pop:4, sub:2, cmp:2, and:1, xor:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x1e0a38 (FUN_00fc0a38). Direct callers (sample): 0x21c540 (FUN_00ffb9ad). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dcb71; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 42 instructions)
```asm
00fbcb71 push ebp
00fbcb72 mov ebp esp
00fbcb74 and esp 0xfffffff8
00fbcb77 sub esp 0x14
00fbcb7a mov eax dword ptr [0x123d730]
00fbcb7f push ebx
00fbcb80 push esi
00fbcb81 xor esi esi
00fbcb83 mov dword ptr [esp + 0x18] ecx
00fbcb87 push edi
00fbcb88 mov dword ptr [esp + 0x18] eax
00fbcb8c mov dword ptr [esp + 0x10] esi
00fbcb90 cmp dword ptr [0x129aa58] esi
00fbcb96 jle 0xfbcbe8
00fbcb98 mov edi esi
00fbcb9a mov dword ptr [esp + 0x14] esi
00fbcb9e mov ebx edi
00fbcba0 mov esi 0x200
00fbcba5 mov edi dword ptr [esp + 0x1c]
00fbcba9 mov ecx dword ptr [edi + 0x1f0]
00fbcbaf add ecx 0x10
00fbcbb2 push eax
00fbcbb3 add ecx ebx
00fbcbb5 call 0xfc0a38
00fbcbba mov eax dword ptr [esp + 0x18]
00fbcbbe add ebx 0x1f0
00fbcbc4 sub esi 1
00fbcbc7 jne 0xfbcba9
00fbcbc9 mov esi dword ptr [esp + 0x10]
00fbcbcd mov edi dword ptr [esp + 0x14]
00fbcbd1 inc esi
00fbcbd2 add edi 0x3e010
```

## Acceptance
The per-RVA result in [acceptance-t313.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t313.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-313` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
