# FUN_00f2dc4c (0x14dc4c)

- Ticket: T-337
- RVA: `0x14dc4c` / VA: `0xf2dc4c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 98 bytes, decoded 98 bytes, 36 instructions
- Body SHA256: `877a8be83ce87efa819c645d7428da9570c8236173f5cdc28944215a625e10b7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x14dc4c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14dc4c.txt`

<!-- procedure-contracts: 0x14dc4c -->

## Observed static contract
- Direct callees observed: 0x32dd81 (FUN_0110dd81)
- Direct callers observed (4 total): 0x14de12 (FUN_00f2dd64), 0x14df14 (FUN_00f2dd64), 0x14dfe0 (FUN_00f2dd64), 0x14e6aa (FUN_00f2e5bc)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:5, pop:5, xor:4, cmp:2, ja:2, imul:1, add:1, test:1, je:1, lea:1, call:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xf2dca9, 0xf2dca9, 0x1179760, 0xf2dca0, 0x110dd81, 0xf2dca8

## Supported behavioral claims
This body a 36-instruction body over 98 retained bytes with 4 observed direct callers. Mnemonic profile: mov:9, push:5, pop:5, xor:4, cmp:2, ja:2, imul:1, add:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32dd81 (FUN_0110dd81). Direct callers (sample): 0x14de12 (FUN_00f2dd64), 0x14df14 (FUN_00f2dd64), 0x14dfe0 (FUN_00f2dd64), 0x14e6aa (FUN_00f2e5bc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14dc4c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00f2dc4c push ebp
00f2dc4d mov ebp esp
00f2dc4f mov eax dword ptr [ebp + 8]
00f2dc52 push esi
00f2dc53 mov esi ecx
00f2dc55 mov ecx dword ptr [ebp + 0xc]
00f2dc58 cmp eax 9
00f2dc5b ja 0xf2dca9
00f2dc5d cmp ecx 9
00f2dc60 ja 0xf2dca9
00f2dc62 mov edx dword ptr [ebp + 0x10]
00f2dc65 push edi
00f2dc66 imul edi eax 0xa
00f2dc69 mov eax dword ptr [esi + 0x2b94]
00f2dc6f xor eax esi
00f2dc71 xor eax 0xf8325fc4
00f2dc76 add edi ecx
00f2dc78 mov ecx dword ptr [edi*4 + 0x1179760]
00f2dc7f xor ecx edx
00f2dc81 xor ecx esi
00f2dc83 mov dword ptr [eax + edi*4] ecx
00f2dc86 test edx edx
00f2dc88 je 0xf2dca0
00f2dc8a lea eax [edx + 0x28]
00f2dc8d push 0
00f2dc8f push eax
00f2dc90 call 0x110dd81
00f2dc95 pop ecx
00f2dc96 pop ecx
00f2dc97 mov dword ptr [esi + edi*4 + 0x36f8] eax
00f2dc9e jmp 0xf2dca8
00f2dca0 and dword ptr [esi + edi*4 + 0x36f8] 0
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
