# FUN_00fb0c9a (0x1d0c9a)

- Ticket: T-591
- RVA: `0x1d0c9a` / VA: `0xfb0c9a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 125 bytes, decoded 125 bytes, 39 instructions
- Body SHA256: `9c360868857ae48e1b0ceda54733bb52b6f64b0c661bea8f78dbc5d781a2194a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-591-0x1d0c9a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d0c9a.txt`

<!-- procedure-contracts: 0x1d0c9a -->

## Observed static contract
- Direct callees observed: 0x1bc406 (FUN_00f9c406), 0x1d8c57 (FUN_00fb8c57)
- Direct callers observed (1 total): 0x1d0b2b (FUN_00fb096a)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:11, push:6, test:4, cmp:3, pop:3, js:2, call:2, je:1, jge:1, imul:1, sete:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123d476, 0x12594c0, 0xfb0d13, 0x123da00, 0x12594c0, 0xfb0d13, 0xfb0d13, 0x123d9fc

## Supported behavioral claims
A 39-instruction body over 125 retained bytes with 1 observed direct caller. Mnemonic profile: mov:11, push:6, test:4, cmp:3, pop:3, js:2, call:2, je:1, jge:1, imul:1, sete:1, xor:1. Branch census: {"calls_direct": 2, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0x1bc406 (FUN_00f9c406), 0x1d8c57 (FUN_00fb8c57). Direct callers (sample): 0x1d0b2b (FUN_00fb096a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d0c9a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00fb0c9a mov cl byte ptr [0x123d476]
00fb0ca0 push ebx
00fb0ca1 push esi
00fb0ca2 push edi
00fb0ca3 cmp byte ptr [0x12594c0] cl
00fb0ca9 je 0xfb0d13
00fb0cab mov eax dword ptr [0x123da00]
00fb0cb0 mov byte ptr [0x12594c0] cl
00fb0cb6 test eax eax
00fb0cb8 js 0xfb0d13
00fb0cba cmp eax dword ptr [0x129aa58]
00fb0cc0 jge 0xfb0d13
00fb0cc2 mov ebx dword ptr [0x129aa54]
00fb0cc8 mov esi dword ptr [0x123d9fc]
00fb0cce imul edi eax 0xf70
00fb0cd4 test cl cl
00fb0cd6 sete al
00fb0cd9 xor edx edx
00fb0cdb test cl cl
00fb0cdd mov byte ptr [edi + ebx + 0x3a] al
00fb0ce1 mov eax dword ptr [0x129aa08]
00fb0ce6 cmovne eax edx
00fb0ce9 mov dword ptr [edi + ebx + 0x5c] eax
00fb0ced cmp byte ptr [0x129aa0d] dl
00fb0cf3 jne 0xfb0d13
00fb0cf5 test esi esi
00fb0cf7 js 0xfb0d13
00fb0cf9 mov ecx 0x83
00fb0cfe call 0xf9c406
00fb0d03 mov cl byte ptr [edi + ebx + 0x3a]
00fb0d07 push esi
00fb0d08 push 5
```

## Acceptance
The per-RVA result in [acceptance-t591.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t591.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-591` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
