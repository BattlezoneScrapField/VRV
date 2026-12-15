# FUN_00fa6bef (0x1c6bef)

- Ticket: T-314
- RVA: `0x1c6bef` / VA: `0xfa6bef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 68 bytes, decoded 68 bytes, 29 instructions
- Body SHA256: `b4830f39c2d7a2dd5bd0db5bf2d85e2c0c090ca6c71c1c2b3c160e43d7d433a3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-314-0x1c6bef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c6bef.txt`

<!-- procedure-contracts: 0x1c6bef -->

## Observed static contract
- Direct callees observed: 0x1e0187 (FUN_00fc0187)
- Direct callers observed (1 total): 0x1d35b6 (FUN_00fb359a)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, cmp:3, xor:2, jbe:1, call:1, test:1, js:1, imul:1, movzx:1, je:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfa6c26, 0xfc0187, 0xfa6c20, 0xfa6c2f, 0xfa6c04, 0xfa6c28

## Supported behavioral claims
This body a 29-instruction body over 68 retained bytes with 1 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, cmp:3, xor:2, jbe:1, call:1, test:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1e0187 (FUN_00fc0187). Direct callers (sample): 0x1d35b6 (FUN_00fb359a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c6bef; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 29 instructions)
```asm
00fa6bef push ebp
00fa6bf0 mov ebp esp
00fa6bf2 push ebx
00fa6bf3 push esi
00fa6bf4 push edi
00fa6bf5 mov edi ecx
00fa6bf7 xor esi esi
00fa6bf9 cmp dword ptr [edi + 0x40] esi
00fa6bfc jbe 0xfa6c26
00fa6bfe mov ebx dword ptr [0x129aa54]
00fa6c04 mov cl byte ptr [esi + edi]
00fa6c07 call 0xfc0187
00fa6c0c test eax eax
00fa6c0e js 0xfa6c20
00fa6c10 imul eax eax 0xf70
00fa6c16 movzx eax byte ptr [eax + ebx + 0x12]
00fa6c1b cmp dword ptr [ebp + 8] eax
00fa6c1e je 0xfa6c2f
00fa6c20 inc esi
00fa6c21 cmp esi dword ptr [edi + 0x40]
00fa6c24 jb 0xfa6c04
00fa6c26 xor al al
00fa6c28 pop edi
00fa6c29 pop esi
00fa6c2a pop ebx
00fa6c2b pop ebp
00fa6c2c ret 4
00fa6c2f mov al 1
00fa6c31 jmp 0xfa6c28
```

## Acceptance
The per-RVA result in [acceptance-t314.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t314.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-314` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
