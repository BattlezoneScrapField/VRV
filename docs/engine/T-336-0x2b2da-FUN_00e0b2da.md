# FUN_00e0b2da (0x2b2da)

- Ticket: T-336
- RVA: `0x2b2da` / VA: `0xe0b2da`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 92 bytes, decoded 92 bytes, 38 instructions
- Body SHA256: `aa8cd78921bd7ddb915a5f8fba513309e86dc248de673d1567512132f0a84f28`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2b2da.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2b2da.txt`

<!-- procedure-contracts: 0x2b2da -->

## Observed static contract
- Direct callees observed: 0x2b485 (FUN_00e0b485), 0x74575 (memcpy)
- Direct callers observed (2 total): 0x2b1bf (FUN_00e0b199), 0x2d4e5 (FUN_00e0d4a8)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:17, push:8, pop:4, call:2, cmp:1, ja:1, sub:1, jmp:1, inc:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xe0b300, 0xe0b31c, 0xe0b485, 0xe54575

## Supported behavioral claims
This body a 38-instruction body over 92 retained bytes with 2 observed direct callers. Mnemonic profile: mov:17, push:8, pop:4, call:2, cmp:1, ja:1, sub:1, jmp:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2b485 (FUN_00e0b485), 0x74575 (memcpy). Direct callers (sample): 0x2b1bf (FUN_00e0b199), 0x2d4e5 (FUN_00e0d4a8). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2b2da; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 38 instructions)
```asm
00e0b2da push ebp
00e0b2db mov ebp esp
00e0b2dd mov eax dword ptr [ebp + 0xc]
00e0b2e0 mov edx dword ptr [ebp + 0x10]
00e0b2e3 push esi
00e0b2e4 push edi
00e0b2e5 push 0xd
00e0b2e7 mov esi ecx
00e0b2e9 pop ecx
00e0b2ea cmp eax ecx
00e0b2ec ja 0xe0b300
00e0b2ee mov edx 0x1c05
00e0b2f3 sub cl al
00e0b2f5 mov word ptr [esi + 0xe] dx
00e0b2f9 mov edi esi
00e0b2fb mov byte ptr [esi + 0xd] cl
00e0b2fe jmp 0xe0b31c
00e0b300 mov ecx 0xc05
00e0b305 mov dword ptr [esi] eax
00e0b307 inc eax
00e0b308 mov word ptr [esi + 0xe] cx
00e0b30c push eax
00e0b30d mov ecx edx
00e0b30f call 0xe0b485
00e0b314 mov edi eax
00e0b316 mov eax dword ptr [ebp + 0xc]
00e0b319 mov dword ptr [esi + 8] edi
00e0b31c push eax
00e0b31d push dword ptr [ebp + 8]
00e0b320 push edi
00e0b321 call 0xe54575
00e0b326 mov eax dword ptr [ebp + 0xc]
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
