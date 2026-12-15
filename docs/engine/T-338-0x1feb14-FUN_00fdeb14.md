# FUN_00fdeb14 (0x1feb14)

- Ticket: T-338
- RVA: `0x1feb14` / VA: `0xfdeb14`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 23 instructions
- Body SHA256: `97661c1e2c31438921aa48c70369bebf3712e81b1142619aed759adf46cea4f6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1feb14.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1feb14.txt`

<!-- procedure-contracts: 0x1feb14 -->

## Observed static contract
- Direct callees observed: 0x219bd7 (FUN_00ff9bd7), 0x1f0f74 (FUN_00fd0f74)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:7, push:4, pop:3, cmp:2, call:2, xor:1, jbe:1, inc:1, jb:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfdeb45, 0xff9bd7, 0xfdeb25, 0xfd0f74

## Supported behavioral claims
This body a 23-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, push:4, pop:3, cmp:2, call:2, xor:1, jbe:1, inc:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x219bd7 (FUN_00ff9bd7), 0x1f0f74 (FUN_00fd0f74). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1feb14; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00fdeb14 push ebp
00fdeb15 mov ebp esp
00fdeb17 push esi
00fdeb18 mov esi ecx
00fdeb1a push edi
00fdeb1b xor edi edi
00fdeb1d cmp dword ptr [esi + 0x4d4] edi
00fdeb23 jbe 0xfdeb45
00fdeb25 mov ecx dword ptr [esi + 0x4d0]
00fdeb2b mov ecx dword ptr [ecx + edi*4]
00fdeb2e call 0xff9bd7
00fdeb33 mov ecx dword ptr [esi + 0x4d0]
00fdeb39 mov dword ptr [ecx + edi*4] eax
00fdeb3c inc edi
00fdeb3d cmp edi dword ptr [esi + 0x4d4]
00fdeb43 jb 0xfdeb25
00fdeb45 push dword ptr [ebp + 8]
00fdeb48 mov ecx esi
00fdeb4a call 0xfd0f74
00fdeb4f pop edi
00fdeb50 pop esi
00fdeb51 pop ebp
00fdeb52 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
