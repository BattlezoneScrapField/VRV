# FUN_00f2faf2 (0x14faf2)

- Ticket: T-654
- RVA: `0x14faf2` / VA: `0xf2faf2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 83 bytes, decoded 83 bytes, 22 instructions
- Body SHA256: `876cc98f628128dc1c6b1cf8b54013f9e65c437af98fabf63138c5aefbda83c6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-654-0x14faf2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14faf2.txt`

<!-- procedure-contracts: 0x14faf2 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x153368 (FUN_00f332cd)
- Branch census: `{"jumps_conditional": 9, "returns": 1}`
- Mnemonic profile: cmp:9, jne:9, mov:2, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf2fb44, 0xf2fb44, 0xf2fb44, 0xf2fb44, 0xf2fb44, 0xf2fb44, 0xf2fb44, 0xf2fb44

## Supported behavioral claims
A 22-instruction body over 83 retained bytes with 1 observed direct caller. Mnemonic profile: cmp:9, jne:9, mov:2, xor:1, ret:1. Branch census: {"jumps_conditional": 9, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x153368 (FUN_00f332cd). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14faf2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00f2faf2 mov edx 0xc0000000
00f2faf7 xor eax eax
00f2faf9 cmp dword ptr [ecx + 0x530] edx
00f2faff jne 0xf2fb44
00f2fb01 cmp dword ptr [ecx + 0x52c] edx
00f2fb07 jne 0xf2fb44
00f2fb09 cmp dword ptr [ecx + 0x538] edx
00f2fb0f jne 0xf2fb44
00f2fb11 cmp dword ptr [ecx + 0x534] edx
00f2fb17 jne 0xf2fb44
00f2fb19 cmp dword ptr [ecx + 0x540] edx
00f2fb1f jne 0xf2fb44
00f2fb21 cmp dword ptr [ecx + 0x544] edx
00f2fb27 jne 0xf2fb44
00f2fb29 cmp dword ptr [ecx + 0x53c] edx
00f2fb2f jne 0xf2fb44
00f2fb31 cmp dword ptr [ecx + 0x550] eax
00f2fb37 jne 0xf2fb44
00f2fb39 cmp dword ptr [ecx + 0x554] -1
00f2fb40 jne 0xf2fb44
00f2fb42 mov al 1
00f2fb44 ret
```

## Acceptance
The per-RVA result in [acceptance-t654.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t654.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-654` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
