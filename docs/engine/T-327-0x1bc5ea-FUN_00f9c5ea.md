# FUN_00f9c5ea (0x1bc5ea)

- Ticket: T-327
- RVA: `0x1bc5ea` / VA: `0xf9c5ea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 88 bytes, decoded 88 bytes, 37 instructions
- Body SHA256: `62f0bb09a8acb32b70a3b5788c9a5c0db8fca454cc9ac96f3d7722942a558673`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0x1bc5ea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bc5ea.txt`

<!-- procedure-contracts: 0x1bc5ea -->

## Observed static contract
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x7458d (memset)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:11, push:8, pop:4, stosd:4, lea:3, call:2, xor:2, rep stosd:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe52e9b, 0xe5458d

## Supported behavioral claims
This body a 37-instruction body over 88 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, push:8, pop:4, stosd:4, lea:3, call:2, xor:2, rep stosd:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x72e9b (FUN_00e52e9b), 0x7458d (memset). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1bc5ea; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
00f9c5ea push ebx
00f9c5eb push esi
00f9c5ec push edi
00f9c5ed mov ebx 0x80
00f9c5f2 mov esi ecx
00f9c5f4 push ebx
00f9c5f5 call 0xe52e9b
00f9c5fa mov dword ptr [esi] eax
00f9c5fc lea edi [esi + 0x28]
00f9c5ff xor eax eax
00f9c601 mov dword ptr [esi + 8] ebx
00f9c604 xor edx edx
00f9c606 mov dword ptr [esi + 0xc] 0x7fffffff
00f9c60d push 8
00f9c60f mov dword ptr [esi + 4] edx
00f9c612 mov dword ptr [esi + 0x10] edx
00f9c615 mov dword ptr [esi + 0x14] edx
00f9c618 pop ecx
00f9c619 rep stosd dword ptr es:[edi] eax
00f9c61b lea edi [esi + 0x18]
00f9c61e mov eax 0xfbfbfbfb
00f9c623 stosd dword ptr es:[edi] eax
00f9c624 push ebx
00f9c625 push edx
00f9c626 stosd dword ptr es:[edi] eax
00f9c627 stosd dword ptr es:[edi] eax
00f9c628 stosd dword ptr es:[edi] eax
00f9c629 lea eax [esi + 0x48]
00f9c62c push eax
00f9c62d call 0xe5458d
00f9c632 add esp 0x10
00f9c635 mov byte ptr [esi + 0xc8] 0
```

## Acceptance
The per-RVA result in [acceptance-t327.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t327.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-327` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
