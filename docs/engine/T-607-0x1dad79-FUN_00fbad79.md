# FUN_00fbad79 (0x1dad79)

- Ticket: T-607
- RVA: `0x1dad79` / VA: `0xfbad79`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 258 bytes, decoded 258 bytes, 74 instructions
- Body SHA256: `699905be8a876dc73b9e3e3ee94fdc744bd9f2c8100c777ef9453ceca3d3cff9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1dad79.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dad79.txt`

<!-- procedure-contracts: 0x1dad79 -->

## Observed static contract
- Direct callees observed: 0x1bc4bc (FUN_00f9c4bc), 0x1dae7b (FUN_00fbae7b), 0x1dd21b (FUN_00fbd21b), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (1 total): 0x1dad2b (FUN_00fbac45)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:24, push:13, cmp:6, add:5, je:5, call:4, pop:4, imul:2, xor:2, inc:2, jb:2, jmp:2
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0xfbadc2, 0xfbadd9, 0xfbadaa, 0xfbade0, 0xfbadca, 0xfbade4, 0xfbae74, 0xf9c4bc

## Supported behavioral claims
A 74-instruction body over 258 retained bytes with 1 observed direct caller. Mnemonic profile: mov:24, push:13, cmp:6, add:5, je:5, call:4, pop:4, imul:2, xor:2, inc:2, jb:2, jmp:2. Branch census: {"calls_direct": 4, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1bc4bc (FUN_00f9c4bc), 0x1dae7b (FUN_00fbae7b), 0x1dd21b (FUN_00fbd21b), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x1dad2b (FUN_00fbac45). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dad79; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 74 instructions)
```asm
00fbad79 push ebp
00fbad7a mov ebp esp
00fbad7c imul edx dword ptr [ebp + 0x1c] 0xf70
00fbad83 mov eax dword ptr [0x129aa54]
00fbad88 push ebx
00fbad89 push esi
00fbad8a imul esi dword ptr [ebp + 0x18] 0xcc
00fbad91 push edi
00fbad92 mov edi ecx
00fbad94 mov dh byte ptr [edx + eax + 0x11]
00fbad98 xor eax eax
00fbad9a mov ecx eax
00fbad9c mov ebx dword ptr [edi + 0x1f4]
00fbada2 add ebx 0x18
00fbada5 add ebx esi
00fbada7 mov dword ptr [ebp + 0x18] ebx
00fbadaa mov ebx dword ptr [ebp + 0x18]
00fbadad mov dl byte ptr [ebx + ecx]
00fbadb0 mov ebx dword ptr [ebp + 0x1c]
00fbadb3 cmp dl 0xfb
00fbadb6 je 0xfbadc2
00fbadb8 cmp dl dh
00fbadba je 0xfbadd9
00fbadbc inc ecx
00fbadbd cmp ecx 0x10
00fbadc0 jb 0xfbadaa
00fbadc2 mov ecx dword ptr [edi + 0x1f4]
00fbadc8 add ecx esi
00fbadca cmp byte ptr [ecx + eax + 0x18] 0xfb
00fbadcf je 0xfbade0
00fbadd1 inc eax
00fbadd2 cmp eax 0x10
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
