# FUN_00f8b1bf (0x1ab1bf)

- Ticket: T-649
- RVA: `0x1ab1bf` / VA: `0xf8b1bf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 85 bytes, decoded 85 bytes, 33 instructions
- Body SHA256: `2a5cddf17a25706af89cb15bea30cfa416f5ccec35690b44639a7a2e540ed726`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-649-0x1ab1bf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ab1bf.txt`

<!-- procedure-contracts: 0x1ab1bf -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x1b6662 (FUN_00f95ac4)
- Branch census: `{"jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, add:4, shl:3, push:3, lea:3, pop:3, cmp:2, xor:1, test:1, jle:1, je:1, inc:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123d730, 0xf8b210, 0xf8b1f5, 0xf8b1e7, 0xf8b210

## Supported behavioral claims
A 33-instruction body over 85 retained bytes with 1 observed direct caller. Mnemonic profile: mov:7, add:4, shl:3, push:3, lea:3, pop:3, cmp:2, xor:1, test:1, jle:1, je:1, inc:1. Branch census: {"jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1b6662 (FUN_00f95ac4). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ab1bf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 33 instructions)
```asm
00f8b1bf mov eax dword ptr [0x123d730]
00f8b1c4 shl eax 4
00f8b1c7 push ebx
00f8b1c8 add ecx eax
00f8b1ca mov ebx edx
00f8b1cc push esi
00f8b1cd push edi
00f8b1ce xor edx edx
00f8b1d0 lea edi [ecx*4 + 0x1290430]
00f8b1d7 mov esi dword ptr [edi]
00f8b1d9 test esi esi
00f8b1db jle 0xf8b210
00f8b1dd mov eax ecx
00f8b1df shl eax 9
00f8b1e2 add eax 0x128a430
00f8b1e7 cmp dword ptr [eax] ebx
00f8b1e9 je 0xf8b1f5
00f8b1eb inc edx
00f8b1ec add eax 4
00f8b1ef cmp edx esi
00f8b1f1 jl 0xf8b1e7
00f8b1f3 jmp 0xf8b210
00f8b1f5 shl ecx 7
00f8b1f8 lea eax [ecx + esi]
00f8b1fb add ecx edx
00f8b1fd mov eax dword ptr [eax*4 + 0x128a42c]
00f8b204 mov dword ptr [ecx*4 + 0x128a430] eax
00f8b20b lea eax [esi - 1]
00f8b20e mov dword ptr [edi] eax
00f8b210 pop edi
00f8b211 pop esi
00f8b212 pop ebx
```

## Acceptance
The per-RVA result in [acceptance-t649.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t649.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-649` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
