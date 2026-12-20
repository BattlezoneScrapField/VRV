# FUN_00fbfa78 (0x1dfa78)

- Ticket: T-607
- RVA: `0x1dfa78` / VA: `0xfbfa78`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 529 bytes, decoded 529 bytes, 130 instructions
- Body SHA256: `996e35d2ca0f9a51cc206aef10ac5df852212837c7c990032638e451ee6f2804`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1dfa78.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dfa78.txt`

<!-- procedure-contracts: 0x1dfa78 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x1bf1e2 (FUN_00f9f1e2), 0x2072b0 (FUN_00fe72b0), 0x32d6a8 (FUN_0110d6a8), 0x120ed (FUN_00df20ed), 0x32d6a8 (FUN_0110d6a8), 0x207695 (FUN_00fe7695), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0x1c325d (FUN_00fa3218), 0x1c329b (FUN_00fa3265)
- Branch census: `{"calls_direct": 8, "calls_indirect": 1, "jumps_conditional": 14, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:44, cmp:14, push:11, add:10, call:9, lea:5, je:4, xor:3, jle:3, cmovne:3, inc:3, jl:3
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0x1124a82, 0xe539f5, 0x123dc48, 0xfbfaa9, 0xf9f1e2, 0x123dc44, 0x123da00, 0x123dc48

## Supported behavioral claims
A 130-instruction body over 529 retained bytes with 2 observed direct callers. Mnemonic profile: mov:44, cmp:14, push:11, add:10, call:9, lea:5, je:4, xor:3, jle:3, cmovne:3, inc:3, jl:3. Branch census: {"calls_direct": 8, "calls_indirect": 1, "jumps_conditional": 14, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x1bf1e2 (FUN_00f9f1e2), 0x2072b0 (FUN_00fe72b0), 0x32d6a8 (FUN_0110d6a8), 0x120ed (FUN_00df20ed), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x1c325d (FUN_00fa3218), 0x1c329b (FUN_00fa3265). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dfa78; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 130 instructions)
```asm
00fbfa78 push 0x18
00fbfa7a mov eax 0x1124a82
00fbfa7f call 0xe539f5
00fbfa84 mov esi edx
00fbfa86 mov edi ecx
00fbfa88 cmp dword ptr [0x123dc48] 0xfffffc22
00fbfa92 mov bl byte ptr [ebp + 8]
00fbfa95 jne 0xfbfaa9
00fbfa97 push ecx
00fbfa98 mov ecx dword ptr [0xb65ce70]
00fbfa9e mov eax esp
00fbfaa0 and dword ptr [eax] 0
00fbfaa3 call 0xf9f1e2
00fbfaa8 pop ecx
00fbfaa9 mov edx dword ptr [0x129aa54]
00fbfaaf mov dword ptr [0x123dc44] edi
00fbfab5 mov edi dword ptr [0x123da00]
00fbfabb imul eax edi 0xf70
00fbfac1 mov dword ptr [0x123dc48] esi
00fbfac7 or esi 0xffffffff
00fbfaca mov byte ptr [0x12a1a56] bl
00fbfad0 cmp bl byte ptr [eax + edx + 0x11]
00fbfad4 jne 0xfbfb31
00fbfad6 mov eax dword ptr [0x12a8e18]
00fbfadb xor edx edx
00fbfadd mov eax dword ptr [eax + 0x78]
00fbfae0 add eax 0xafc8
00fbfae5 mov dword ptr [ebp + 8] eax
00fbfae8 cmp dword ptr [0x129aa58] edx
00fbfaee jle 0xfbfc32
00fbfaf4 mov ecx dword ptr [0x129aa54]
00fbfafa add ecx 0x11
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
