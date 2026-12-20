# FUN_00fa1ab7 (0x1c1ab7)

- Ticket: T-609
- RVA: `0x1c1ab7` / VA: `0xfa1ab7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 158 bytes, decoded 158 bytes, 62 instructions
- Body SHA256: `30caaa0fd8b25c9303f7a070c314eeb1d73a81d21b0261a5f9bc5f0f34fa0613`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-609-0x1c1ab7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c1ab7.txt`

<!-- procedure-contracts: 0x1c1ab7 -->

## Observed static contract
- Direct callees observed: 0x5c930 (FUN_00e3c930)
- Direct callers observed (1 total): 0x1c1ba0 (FUN_00fa1b55)
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 7, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:14, push:7, je:7, cmp:6, xor:6, pop:5, test:3, jmp:3, inc:3, call:3, cmovne:2, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfa1b4f, 0xfa1aec, 0xfa1aee, 0xfa1b1f, 0xfa1b15, 0xfa1b17, 0xe3c930, 0xfa1b4f

## Supported behavioral claims
A 62-instruction body over 158 retained bytes with 1 observed direct caller. Mnemonic profile: mov:14, push:7, je:7, cmp:6, xor:6, pop:5, test:3, jmp:3, inc:3, call:3, cmovne:2, and:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 7, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x5c930 (FUN_00e3c930). Direct callers (sample): 0x1c1ba0 (FUN_00fa1b55). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c1ab7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 62 instructions)
```asm
00fa1ab7 push ebp
00fa1ab8 mov ebp esp
00fa1aba and esp 0xfffffff8
00fa1abd push ecx
00fa1abe push ecx
00fa1abf push esi
00fa1ac0 mov esi ecx
00fa1ac2 push edi
00fa1ac3 cmp byte ptr [esi + 0x29] 0
00fa1ac7 je 0xfa1b4f
00fa1acd mov eax dword ptr [0x12a2ec0]
00fa1ad2 xor edi edi
00fa1ad4 mov al byte ptr [eax + 0x8d6]
00fa1ada mov byte ptr [esp + 0xf] al
00fa1ade mov eax dword ptr [0x1263584]
00fa1ae3 test eax eax
00fa1ae5 je 0xfa1aec
00fa1ae7 mov ecx dword ptr [eax + 0x18]
00fa1aea jmp 0xfa1aee
00fa1aec mov ecx edi
00fa1aee movzx eax byte ptr [esp + 0xf]
00fa1af3 xor edx edx
00fa1af5 cmp ecx 0x5b31647e
00fa1afb cmovne edx eax
00fa1afe xor ecx ecx
00fa1b00 inc ecx
00fa1b01 cmp byte ptr [esi + 0x2b] dl
00fa1b04 je 0xfa1b1f
00fa1b06 mov ecx dword ptr [esi + 0x18]
00fa1b09 mov byte ptr [esi + 0x2b] dl
00fa1b0c test dl dl
00fa1b0e je 0xfa1b15
```

## Acceptance
The per-RVA result in [acceptance-t609.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t609.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-609` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
