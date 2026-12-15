# FUN_00dec2bc (0xc2bc)

- Ticket: T-337
- RVA: `0xc2bc` / VA: `0xdec2bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 620 bytes, decoded 620 bytes, 267 instructions
- Body SHA256: `bb60e6843b31dfe547865626e6d6653fcd7d52f273aeec2a8c4e87f6121a129d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xc2bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc2bc.txt`

<!-- procedure-contracts: 0xc2bc -->

## Observed static contract
- Direct callees observed: 0xc7aa (FUN_00dec7aa), 0xc7aa (FUN_00dec7aa), 0xc7aa (FUN_00dec7aa), 0xc7aa (FUN_00dec7aa)
- Direct callers observed (1 total): 0xc22d (FUN_00dec1fc)
- Branch census: `{"calls_direct": 4, "calls_indirect": 8, "jumps_conditional": 24, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:118, push:28, pop:21, cmp:16, add:13, call:12, jne:10, sub:8, test:8, lea:6, jmp:5, je:5
- SSE/FPU mnemonics: none
- Stack memory operands: 58
- Image immediates referenced: 0xdec345, 0xdec7aa, 0xdec7aa, 0xdec7aa, 0xdec347, 0xdec7aa, 0xdec387, 0xdec384

## Supported behavioral claims
This body a 267-instruction body over 620 retained bytes with 1 observed direct callers. Mnemonic profile: mov:118, push:28, pop:21, cmp:16, add:13, call:12, jne:10, sub:8. Branch census: {"calls_direct": 4, "calls_indirect": 8, "jumps_conditional": 24, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0xc7aa (FUN_00dec7aa), 0xc7aa (FUN_00dec7aa), 0xc7aa (FUN_00dec7aa), 0xc7aa (FUN_00dec7aa). Direct callers (sample): 0xc22d (FUN_00dec1fc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc2bc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 267 instructions)
```asm
00dec2bc push ebp
00dec2bd mov ebp esp
00dec2bf sub esp 0x14
00dec2c2 mov dword ptr [ebp - 0x14] ecx
00dec2c5 mov ecx dword ptr [ebp + 8]
00dec2c8 mov eax ecx
00dec2ca sub eax edx
00dec2cc mov dword ptr [ebp - 0xc] edx
00dec2cf sar eax 4
00dec2d2 add ecx -8
00dec2d5 push ebx
00dec2d6 push esi
00dec2d7 push edi
00dec2d8 lea ebx [edx + eax*8]
00dec2db mov dword ptr [ebp - 0x10] ecx
00dec2de mov eax ecx
00dec2e0 sub eax edx
00dec2e2 sar eax 3
00dec2e5 cmp eax 0x28
00dec2e8 jle 0xdec345
00dec2ea push dword ptr [ebp + 0xc]
00dec2ed inc eax
00dec2ee sar eax 3
00dec2f1 mov esi eax
00dec2f3 mov edi eax
00dec2f5 shl esi 3
00dec2f8 shl edi 4
00dec2fb lea ecx [esi + edx]
00dec2fe lea eax [edi + edx]
00dec301 mov dword ptr [ebp - 8] ecx
00dec304 mov edx ecx
00dec306 mov ecx dword ptr [ebp - 0xc]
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
