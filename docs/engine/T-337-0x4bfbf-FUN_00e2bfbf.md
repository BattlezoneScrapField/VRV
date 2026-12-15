# FUN_00e2bfbf (0x4bfbf)

- Ticket: T-337
- RVA: `0x4bfbf` / VA: `0xe2bfbf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 153 bytes, decoded 153 bytes, 59 instructions
- Body SHA256: `904b19a1714dc02ddbca69b0a931e637bd52586ee56dad340408a5cfea12af15`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x4bfbf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4bfbf.txt`

<!-- procedure-contracts: 0x4bfbf -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x4b1de (FUN_00e2b141)
- Branch census: `{"calls_indirect": 3, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:16, push:14, pop:5, add:4, xor:3, call:3, test:3, jne:2, jmp:2, div:1, shl:1, jle:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0x11cbdb8, 0x1245d90, 0xe2bff7, 0xe2c051, 0x11cbdb8, 0x1245d90, 0xe2c02d, 0x11cbdb8

## Supported behavioral claims
This body a 59-instruction body over 153 retained bytes with 1 observed direct callers. Mnemonic profile: mov:16, push:14, pop:5, add:4, xor:3, call:3, test:3, jne:2. Branch census: {"calls_indirect": 3, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x4b1de (FUN_00e2b141). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4bfbf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 59 instructions)
```asm
00e2bfbf push ebx
00e2bfc0 push ebp
00e2bfc1 push esi
00e2bfc2 push edi
00e2bfc3 mov ebp ecx
00e2bfc5 xor edx edx
00e2bfc7 push 0xc
00e2bfc9 pop ecx
00e2bfca push dword ptr [esp + 0x20]
00e2bfce mov eax dword ptr [ebp + 0x10]
00e2bfd1 xor edi edi
00e2bfd3 div ecx
00e2bfd5 push 0x11cbdb8
00e2bfda push dword ptr [ebp + 0x10]
00e2bfdd mov ebx eax
00e2bfdf call dword ptr [0x1245d90]
00e2bfe5 mov esi dword ptr [esp + 0x20]
00e2bfe9 add esp 0xc
00e2bfec mov dword ptr [esi + 8] eax
00e2bfef test eax eax
00e2bff1 jne 0xe2bff7
00e2bff3 xor al al
00e2bff5 jmp 0xe2c051
00e2bff7 push dword ptr [esp + 0x20]
00e2bffb mov eax ebx
00e2bffd shl eax 2
00e2c000 push 0x11cbdb8
00e2c005 push eax
00e2c006 call dword ptr [0x1245d90]
00e2c00c mov ecx dword ptr [esi + 8]
00e2c00f add esp 0xc
00e2c012 mov dword ptr [esi] eax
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
