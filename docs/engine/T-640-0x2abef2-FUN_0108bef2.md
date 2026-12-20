# FUN_0108bef2 (0x2abef2)

- Ticket: T-640
- RVA: `0x2abef2` / VA: `0x108bef2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 115 bytes, decoded 115 bytes, 55 instructions
- Body SHA256: `5f253f269af13658a1ab63fb343c856013bf9d0e6393dd3b391090b289677c87`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-640-0x2abef2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2abef2.txt`

<!-- procedure-contracts: 0x2abef2 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x2922a8 (FUN_0107220e)
- Branch census: `{"jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:21, push:4, cmp:4, pop:4, test:3, inc:3, cdq:2, idiv:2, jns:2, jne:2, dec:2, jle:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x108bf09, 0x108bf5f, 0x108bf26, 0x108bf0e, 0x108bf46, 0x108bf46, 0x108bf5e, 0x108bf50

## Supported behavioral claims
A 55-instruction body over 115 retained bytes with 1 observed direct caller. Mnemonic profile: mov:21, push:4, cmp:4, pop:4, test:3, inc:3, cdq:2, idiv:2, jns:2, jne:2, dec:2, jle:1. Branch census: {"jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2922a8 (FUN_0107220e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2abef2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 55 instructions)
```asm
0108bef2 push ecx
0108bef3 cmp dword ptr [esp + 8] 0x10
0108bef8 push ebp
0108bef9 push edi
0108befa mov edi edx
0108befc mov ebp ecx
0108befe mov dword ptr [esp + 8] edi
0108bf02 jle 0x108bf09
0108bf04 mov byte ptr [edi] 0
0108bf07 jmp 0x108bf5f
0108bf09 push esi
0108bf0a mov esi edi
0108bf0c mov edi ebp
0108bf0e mov eax edi
0108bf10 cdq
0108bf11 idiv dword ptr [esp + 0x14]
0108bf15 mov eax edi
0108bf17 mov ecx edx
0108bf19 cdq
0108bf1a idiv dword ptr [esp + 0x14]
0108bf1e mov edi eax
0108bf20 test ecx ecx
0108bf22 jns 0x108bf26
0108bf24 neg ecx
0108bf26 mov al byte ptr [ecx + 0x11cbc60]
0108bf2c mov byte ptr [esi] al
0108bf2e inc esi
0108bf2f test edi edi
0108bf31 jne 0x108bf0e
0108bf33 mov edi dword ptr [esp + 0xc]
0108bf37 test ebp ebp
0108bf39 jns 0x108bf46
```

## Acceptance
The per-RVA result in [acceptance-t640.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t640.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-640` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
