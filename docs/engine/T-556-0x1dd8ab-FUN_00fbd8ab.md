# FUN_00fbd8ab (0x1dd8ab)

- Ticket: T-556
- RVA: `0x1dd8ab` / VA: `0xfbd8ab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 298 bytes, decoded 298 bytes, 117 instructions
- Body SHA256: `575a8e4b890ec6af1f0f9aa9d85036af1e92937b2b97e6d3f4d1fbb9af637c29`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-556-0x1dd8ab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dd8ab.txt`

<!-- procedure-contracts: 0x1dd8ab -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x1e01cd (FUN_00fc01b5)
- Branch census: `{"calls_indirect": 4, "jumps_conditional": 15, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:24, push:19, cmp:9, pop:9, test:7, jne:7, add:6, xor:5, inc:5, call:4, jmp:3, lea:3
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0xfbd8be, 0xfbd9d2, 0xfbd8c5, 0xfbd90d, 0x1133958, 0xfbd8ee, 0xfbd90b, 0x11b29e8

## Supported behavioral claims
A 117-instruction body over 298 retained bytes with 1 observed direct caller. Mnemonic profile: mov:24, push:19, cmp:9, pop:9, test:7, jne:7, add:6, xor:5, inc:5, call:4, jmp:3, lea:3. Branch census: {"calls_indirect": 4, "jumps_conditional": 15, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1e01cd (FUN_00fc01b5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dd8ab; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 117 instructions)
```asm
00fbd8ab push ebp
00fbd8ac mov ebp esp
00fbd8ae push ecx
00fbd8af push ecx
00fbd8b0 push edi
00fbd8b1 mov edi ecx
00fbd8b3 test edi edi
00fbd8b5 jne 0xfbd8be
00fbd8b7 xor al al
00fbd8b9 jmp 0xfbd9d2
00fbd8be push ebx
00fbd8bf push esi
00fbd8c0 xor bl bl
00fbd8c2 lea edx [ecx + 1]
00fbd8c5 mov al byte ptr [ecx]
00fbd8c7 inc ecx
00fbd8c8 test al al
00fbd8ca jne 0xfbd8c5
00fbd8cc sub ecx edx
00fbd8ce cmp ecx 1
00fbd8d1 jae 0xfbd90d
00fbd8d3 mov esi dword ptr [0x1133958]
00fbd8d9 push -1
00fbd8db push dword ptr [0xb65ce14]
00fbd8e1 push 0x21
00fbd8e3 push edi
00fbd8e4 call esi
00fbd8e6 mov ecx edi
00fbd8e8 add esp 0x10
00fbd8eb lea edx [ecx + 1]
00fbd8ee mov al byte ptr [ecx]
00fbd8f0 inc ecx
```

## Acceptance
The per-RVA result in [acceptance-t556.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t556.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-556` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
