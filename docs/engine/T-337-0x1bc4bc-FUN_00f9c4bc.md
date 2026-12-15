# FUN_00f9c4bc (0x1bc4bc)

- Ticket: T-337
- RVA: `0x1bc4bc` / VA: `0xf9c4bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 72 bytes, decoded 72 bytes, 30 instructions
- Body SHA256: `8975410e9399ca0c21c341cbb9eec26f2ca7c6b57a7295934d95fae7934b34dd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1bc4bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bc4bc.txt`

<!-- procedure-contracts: 0x1bc4bc -->

## Observed static contract
- Direct callees observed: 0x1bc660 (FUN_00f9c660), 0x1bc695 (FUN_00f9c695)
- Direct callers observed (1 total): 0x1dadfc (FUN_00fbad79)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: push:8, mov:6, pop:4, cmp:2, call:2, xor:1, jbe:1, movzx:1, test:1, jne:1, inc:1, jb:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xf9c4fe, 0xf9c660, 0xf9c4f3, 0xf9c695, 0xf9c4d1

## Supported behavioral claims
This body a 30-instruction body over 72 retained bytes with 1 observed direct callers. Mnemonic profile: push:8, mov:6, pop:4, cmp:2, call:2, xor:1, jbe:1, movzx:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x1bc660 (FUN_00f9c660), 0x1bc695 (FUN_00f9c695). Direct callers (sample): 0x1dadfc (FUN_00fbad79). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1bc4bc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00f9c4bc push ebp
00f9c4bd mov ebp esp
00f9c4bf push ebx
00f9c4c0 push esi
00f9c4c1 mov esi ecx
00f9c4c3 xor bl bl
00f9c4c5 cmp byte ptr [esi + 0xc8] bl
00f9c4cb jbe 0xf9c4fe
00f9c4cd mov ecx dword ptr [ebp + 8]
00f9c4d0 push edi
00f9c4d1 movzx eax bl
00f9c4d4 mov edi dword ptr [esi + eax*4 + 0x48]
00f9c4d8 mov al byte ptr [esi + eax + 0x28]
00f9c4dc push edi
00f9c4dd push eax
00f9c4de mov dword ptr [ebp + 8] eax
00f9c4e1 call 0xf9c660
00f9c4e6 test al al
00f9c4e8 jne 0xf9c4f3
00f9c4ea push edi
00f9c4eb push dword ptr [ebp + 8]
00f9c4ee call 0xf9c695
00f9c4f3 inc bl
00f9c4f5 cmp bl byte ptr [esi + 0xc8]
00f9c4fb jb 0xf9c4d1
00f9c4fd pop edi
00f9c4fe pop esi
00f9c4ff pop ebx
00f9c500 pop ebp
00f9c501 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
