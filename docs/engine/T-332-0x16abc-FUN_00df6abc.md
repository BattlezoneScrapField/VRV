# FUN_00df6abc (0x16abc)

- Ticket: T-332
- RVA: `0x16abc` / VA: `0xdf6abc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 247 bytes, decoded 247 bytes, 94 instructions
- Body SHA256: `e0a80a7a0ea3e5c92ae92fb1de69893c6fa6246d3996bf6df3a147a8bfd2401f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x16abc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x16abc.txt`

<!-- procedure-contracts: 0x16abc -->

## Observed static contract
- Direct callees observed: 0x73a97 (__EH_prolog3_catch_GS), 0x16cb7 (FUN_00df6cb7), 0x16cb7 (FUN_00df6cb7), 0x739e4 (FUN_00e539e4)
- Direct callers observed (1 total): 0xfe4a6 (FUN_00ede354)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 16, "jumps_direct": 6, "returns": 1}`
- Mnemonic profile: mov:38, cmp:13, push:11, jmp:6, je:6, call:4, jne:4, jg:2, jl:2, jae:2, lea:2, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 12
- Image immediates referenced: 0x1119499, 0xe53a97, 0xdf6b05, 0xdf6b00, 0xdf6afa, 0xdf6b00, 0xdf6b05, 0xdf6ae7

## Supported behavioral claims
This body a 94-instruction body over 247 retained bytes with 1 observed direct callers. Mnemonic profile: mov:38, cmp:13, push:11, jmp:6, je:6, call:4, jne:4, jg:2. Branch census: {"calls_direct": 4, "jumps_conditional": 16, "jumps_direct": 6, "returns": 1}. Resolved callees (sample): 0x73a97 (__EH_prolog3_catch_GS), 0x16cb7 (FUN_00df6cb7), 0x16cb7 (FUN_00df6cb7), 0x739e4 (FUN_00e539e4). Direct callers (sample): 0xfe4a6 (FUN_00ede354). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x16abc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 94 instructions)
```asm
00df6abc push 0x14
00df6abe mov eax 0x1119499
00df6ac3 call 0xe53a97
00df6ac8 mov al byte ptr [ebp + 0x14]
00df6acb mov cl 1
00df6acd and dword ptr [ebp - 4] 0
00df6ad1 mov ebx dword ptr [0x14b8268]
00df6ad7 mov edx ebx
00df6ad9 mov esi dword ptr [ebp + 8]
00df6adc mov edi dword ptr [ebp + 0x10]
00df6adf mov byte ptr [ebp - 0x20] al
00df6ae2 mov eax dword ptr [edx + 4]
00df6ae5 jmp 0xdf6b05
00df6ae7 mov ecx dword ptr [edi + 4]
00df6aea mov edx eax
00df6aec cmp ecx dword ptr [eax + 0x14]
00df6aef jg 0xdf6b00
00df6af1 jl 0xdf6afa
00df6af3 mov ecx dword ptr [edi]
00df6af5 cmp ecx dword ptr [eax + 0x10]
00df6af8 jae 0xdf6b00
00df6afa mov eax dword ptr [eax]
00df6afc mov cl 1
00df6afe jmp 0xdf6b05
00df6b00 mov eax dword ptr [eax + 8]
00df6b03 xor cl cl
00df6b05 cmp byte ptr [eax + 0xd] 0
00df6b09 mov byte ptr [ebp - 0x18] cl
00df6b0c je 0xdf6ae7
00df6b0e mov eax edx
00df6b10 test cl cl
00df6b12 je 0xdf6b79
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
