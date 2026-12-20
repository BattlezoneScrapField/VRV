# FUN_00fbaa8d (0x1daa8d)

- Ticket: T-616
- RVA: `0x1daa8d` / VA: `0xfbaa8d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 336 bytes, decoded 336 bytes, 107 instructions
- Body SHA256: `d2cda33564a491fe710b3b874df447e364f8da0e11cc52f17193d563868ba327`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-616-0x1daa8d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1daa8d.txt`

<!-- procedure-contracts: 0x1daa8d -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x1daa65 (FUN_00fba904)
- Branch census: `{"jumps_conditional": 8, "returns": 1}`
- Mnemonic profile: mov:43, cmp:8, push:7, pop:6, movzx:6, lea:5, sub:4, xor:4, add:4, jle:3, inc:3, cmovs:2
- SSE/FPU mnemonics: none
- Stack memory operands: 23
- Image immediates referenced: 0xfbabcd, 0xfbabb8, 0xfbab0b, 0xfbabb8, 0xfbabb8, 0xfbaba3, 0xfbab6c, 0xfbaaf0

## Supported behavioral claims
A 107-instruction body over 336 retained bytes with 1 observed direct caller. Mnemonic profile: mov:43, cmp:8, push:7, pop:6, movzx:6, lea:5, sub:4, xor:4, add:4, jle:3, inc:3, cmovs:2. Branch census: {"jumps_conditional": 8, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1daa65 (FUN_00fba904). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1daa8d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 107 instructions)
```asm
00fbaa8d push ebp
00fbaa8e mov ebp esp
00fbaa90 sub esp 0x18
00fbaa93 push esi
00fbaa94 push edi
00fbaa95 mov edi ecx
00fbaa97 mov ecx dword ptr [ebp + 8]
00fbaa9a push 0
00fbaa9c mov dword ptr [ebp - 0x18] edi
00fbaa9f mov eax dword ptr [edi + 0x1f8]
00fbaaa5 mov eax dword ptr [eax + 4]
00fbaaa8 mov dword ptr [ecx] eax
00fbaaaa mov eax dword ptr [0x12a8e18]
00fbaaaf mov edx dword ptr [edi + 0x1f8]
00fbaab5 mov esi dword ptr [eax + 0x68]
00fbaab8 sub esi dword ptr [edx + 4]
00fbaabb mov edx 0xffff
00fbaac0 pop eax
00fbaac1 cmovs esi eax
00fbaac4 cmp esi edx
00fbaac6 movzx eax si
00fbaac9 push 6
00fbaacb cmovg eax edx
00fbaace xor esi esi
00fbaad0 pop edx
00fbaad1 mov word ptr [ecx + 4] ax
00fbaad5 mov dword ptr [ebp - 0xc] edx
00fbaad8 cmp dword ptr [0x129aa58] esi
00fbaade jle 0xfbabcd
00fbaae4 mov eax dword ptr [0x129aa54]
00fbaae9 add eax 0x11
00fbaaec mov dword ptr [ebp - 0x10] eax
```

## Acceptance
The per-RVA result in [acceptance-t616.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t616.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-616` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
