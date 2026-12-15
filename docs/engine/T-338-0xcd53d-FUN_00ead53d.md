# FUN_00ead53d (0xcd53d)

- Ticket: T-338
- RVA: `0xcd53d` / VA: `0xead53d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 74 bytes, decoded 74 bytes, 35 instructions
- Body SHA256: `d8955321415f1731628b64b61a91f9dd1a064b1a29b5c0c69387eb51e27690de`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xcd53d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcd53d.txt`

<!-- procedure-contracts: 0xcd53d -->

## Observed static contract
- Direct callees observed: 0xa1910 (FUN_00e81910)
- Direct callers observed (1 total): 0xcd5b6 (FUN_00ead58d)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:10, stosd:9, push:4, xor:4, lea:3, pop:3, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe81910, 0x118b994

## Supported behavioral claims
This body a 35-instruction body over 74 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, stosd:9, push:4, xor:4, lea:3, pop:3, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xa1910 (FUN_00e81910). Direct callers (sample): 0xcd5b6 (FUN_00ead58d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcd53d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00ead53d push ebx
00ead53e push esi
00ead53f push edi
00ead540 xor ebx ebx
00ead542 mov esi ecx
00ead544 push ebx
00ead545 call 0xe81910
00ead54a mov dword ptr [esi + 0x18] ebx
00ead54d lea edi [esi + 0x1c]
00ead550 mov dword ptr [esi] 0x118b994
00ead556 xor eax eax
00ead558 stosd dword ptr es:[edi] eax
00ead559 stosd dword ptr es:[edi] eax
00ead55a stosd dword ptr es:[edi] eax
00ead55b xor eax eax
00ead55d mov dword ptr [esi + 0x28] ebx
00ead560 lea edi [esi + 0x38]
00ead563 mov dword ptr [esi + 0x2c] ebx
00ead566 mov dword ptr [esi + 0x30] ebx
00ead569 mov dword ptr [esi + 0x34] 1
00ead570 stosd dword ptr es:[edi] eax
00ead571 stosd dword ptr es:[edi] eax
00ead572 stosd dword ptr es:[edi] eax
00ead573 xor eax eax
00ead575 mov dword ptr [esi + 0x44] ebx
00ead578 lea edi [esi + 0x48]
00ead57b stosd dword ptr es:[edi] eax
00ead57c stosd dword ptr es:[edi] eax
00ead57d stosd dword ptr es:[edi] eax
00ead57e mov eax esi
00ead580 pop edi
00ead581 mov dword ptr [esi + 0x14] ebx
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
