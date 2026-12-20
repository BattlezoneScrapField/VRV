# FUN_00fb86ab (0x1d86ab)

- Ticket: T-607
- RVA: `0x1d86ab` / VA: `0xfb86ab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 785 bytes, decoded 785 bytes, 233 instructions
- Body SHA256: `2ced63f0702331cb01c67f5c74d89cebeb1ce15a75e763d895f67b9f69f91ffe`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1d86ab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d86ab.txt`

<!-- procedure-contracts: 0x1d86ab -->

## Observed static contract
- Direct callees observed: 0x1d86ab (FUN_00fb86ab), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225), 0x1c8c86 (FUN_00fa8c86), 0x1bc406 (FUN_00f9c406), 0x1d8c57 (FUN_00fb8c57), 0x1d8c57 (FUN_00fb8c57)
- Direct callers observed (14 total): 0xd4703 (Network_SetInteger), 0x1c90ba (FUN_00fa8c86), 0x1c9132 (FUN_00fa8c86), 0x1c91ca (FUN_00fa8c86), 0x1c9766 (FUN_00fa8c86), 0x1ca989 (FUN_00faa792), 0x1ca9b2 (FUN_00faa792), 0x1caa2e (FUN_00faa792)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 35, "jumps_direct": 10, "returns": 1}`
- Mnemonic profile: mov:83, cmp:22, je:16, push:15, test:12, jmp:10, jne:8, call:7, and:6, inc:5, add:5, imul:5
- SSE/FPU mnemonics: none
- Stack memory operands: 54
- Image immediates referenced: 0xfb86ee, 0xfb86da, 0xfb8740, 0xfb873c, 0xfb8723, 0xfb8770, 0xfb8756, 0xfb8742

## Supported behavioral claims
A 233-instruction body over 785 retained bytes with 14 observed direct callers. Mnemonic profile: mov:83, cmp:22, je:16, push:15, test:12, jmp:10, jne:8, call:7, and:6, inc:5, add:5, imul:5. Branch census: {"calls_direct": 7, "jumps_conditional": 35, "jumps_direct": 10, "returns": 1}. Resolved callees (sample): 0x1d86ab (FUN_00fb86ab), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225), 0x1c8c86 (FUN_00fa8c86), 0x1bc406 (FUN_00f9c406), 0x1d8c57 (FUN_00fb8c57). Direct callers (sample): 0xd4703 (Network_SetInteger), 0x1c90ba (FUN_00fa8c86), 0x1c9132 (FUN_00fa8c86), 0x1c91ca (FUN_00fa8c86), 0x1c9766 (FUN_00fa8c86), 0x1ca989 (FUN_00faa792). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d86ab; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 233 instructions)
```asm
00fb86ab push ebp
00fb86ac mov ebp esp
00fb86ae and esp 0xfffffff8
00fb86b1 sub esp 0x24
00fb86b4 push ebx
00fb86b5 mov eax 0xa5a5a5a5
00fb86ba mov dword ptr [esp + 0xc] edx
00fb86be push esi
00fb86bf xor ebx ebx
00fb86c1 mov dword ptr [esp + 0x28] ecx
00fb86c5 push edi
00fb86c6 mov dword ptr [esp + 0x20] eax
00fb86ca mov esi eax
00fb86cc mov byte ptr [esp + 0x10] bl
00fb86d0 mov edi ebx
00fb86d2 mov dword ptr [esp + 0x28] eax
00fb86d6 mov dword ptr [esp + 0x18] eax
00fb86da cmp ecx dword ptr [edi*4 + 0x129b910]
00fb86e1 je 0xfb86ee
00fb86e3 inc edi
00fb86e4 cmp edi 0x180
00fb86ea jl 0xfb86da
00fb86ec jmp 0xfb8740
00fb86ee mov eax dword ptr [edi*4 + 0x129b310]
00fb86f5 mov dword ptr [esp + 0x20] edi
00fb86f9 mov dword ptr [esp + 0x24] eax
00fb86fd mov dword ptr [edi*4 + 0x129b310] edx
00fb8704 cmp edi 0x80
00fb870a jl 0xfb873c
00fb870c lea eax [edi - 0x80]
00fb870f mov byte ptr [esp + 0x10] 1
00fb8714 mov ecx eax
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
