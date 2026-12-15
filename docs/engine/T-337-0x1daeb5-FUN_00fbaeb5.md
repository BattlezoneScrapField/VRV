# FUN_00fbaeb5 (0x1daeb5)

- Ticket: T-337
- RVA: `0x1daeb5` / VA: `0xfbaeb5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 147 bytes, decoded 147 bytes, 44 instructions
- Body SHA256: `29951f81c78540af9266fadbf1d014157d17ff2491531aa74d14c965eaa43e5f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1daeb5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1daeb5.txt`

<!-- procedure-contracts: 0x1daeb5 -->

## Observed static contract
- Direct callees observed: 0x1db234 (FUN_00fbb234), 0x1e04ca (FUN_00fc04ca), 0x1db234 (FUN_00fbb234)
- Direct callers observed (1 total): 0x1df759 (FUN_00fbf4dd)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:14, push:6, add:5, cmp:3, call:3, pop:3, lea:2, ja:1, imul:1, jge:1, sub:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xfbaf42, 0xfbb234, 0xfbaf30, 0xfc04ca, 0xfbaf06, 0xfbaee1, 0xfbb234

## Supported behavioral claims
This body a 44-instruction body over 147 retained bytes with 1 observed direct callers. Mnemonic profile: mov:14, push:6, add:5, cmp:3, call:3, pop:3, lea:2, ja:1. Branch census: {"calls_direct": 3, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x1db234 (FUN_00fbb234), 0x1e04ca (FUN_00fc04ca), 0x1db234 (FUN_00fbb234). Direct callers (sample): 0x1df759 (FUN_00fbf4dd). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1daeb5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 44 instructions)
```asm
00fbaeb5 push ebp
00fbaeb6 mov ebp esp
00fbaeb8 push ecx
00fbaeb9 push ebx
00fbaeba push edi
00fbaebb mov edi dword ptr [ebp + 8]
00fbaebe mov ebx ecx
00fbaec0 mov dword ptr [ebp - 4] ebx
00fbaec3 cmp edi 0xf
00fbaec6 ja 0xfbaf42
00fbaec8 mov ecx dword ptr [ebx + 0x1f0]
00fbaece push esi
00fbaecf imul esi edi 0x3e010
00fbaed5 add ecx esi
00fbaed7 call 0xfbb234
00fbaedc cmp edi 0xf
00fbaedf jge 0xfbaf30
00fbaee1 mov ecx dword ptr [ebx + 0x1f0]
00fbaee7 lea edi [esi + 0x10]
00fbaeea add edi ecx
00fbaeec mov ebx 0x200
00fbaef1 mov eax dword ptr [ecx + esi + 0x3e010]
00fbaef8 mov dword ptr [ecx + esi] eax
00fbaefb mov eax dword ptr [ecx + esi + 0x3e014]
00fbaf02 mov dword ptr [ecx + esi + 4] eax
00fbaf06 lea eax [edi + 0x3e010]
00fbaf0c mov ecx edi
00fbaf0e push eax
00fbaf0f call 0xfc04ca
00fbaf14 add edi 0x1f0
00fbaf1a sub ebx 1
00fbaf1d jne 0xfbaf06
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
