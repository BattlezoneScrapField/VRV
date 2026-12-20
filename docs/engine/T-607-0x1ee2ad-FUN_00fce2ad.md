# FUN_00fce2ad (0x1ee2ad)

- Ticket: T-607
- RVA: `0x1ee2ad` / VA: `0xfce2ad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 291 bytes, decoded 291 bytes, 73 instructions
- Body SHA256: `0f323c7c795ffec27eb603cd58a824db98153441c1f2f6781a794985543507fd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1ee2ad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ee2ad.txt`

<!-- procedure-contracts: 0x1ee2ad -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:39, push:10, add:5, pop:4, test:3, shl:3, js:2, je:2, call:2, cmp:1, imul:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfce377, 0xfce33e, 0xfce33e, 0x11a0848, 0x11b6514, 0x11b6830, 0x110d6a8, 0x110d53a

## Supported behavioral claims
A 73-instruction body over 291 retained bytes with 0 observed direct callers. Mnemonic profile: mov:39, push:10, add:5, pop:4, test:3, shl:3, js:2, je:2, call:2, cmp:1, imul:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ee2ad; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 73 instructions)
```asm
00fce2ad push ebp
00fce2ae mov ebp esp
00fce2b0 push esi
00fce2b1 mov esi dword ptr [ebp + 8]
00fce2b4 push edi
00fce2b5 mov edi ecx
00fce2b7 mov eax dword ptr [edi + 4]
00fce2ba test eax eax
00fce2bc js 0xfce377
00fce2c2 mov ecx dword ptr [0xb690d30]
00fce2c8 mov edx eax
00fce2ca test ecx ecx
00fce2cc je 0xfce33e
00fce2ce shl eax 0xe
00fce2d1 add eax 0xb684c00
00fce2d6 cmp eax ecx
00fce2d8 je 0xfce33e
00fce2da push ebx
00fce2db mov dword ptr [0xb642060] 0x11a0848
00fce2e5 mov ebx 0x11b6514
00fce2ea mov dword ptr [0xb642058] ebx
00fce2f0 mov dword ptr [0xb64205c] 0xa00
00fce2fa mov dword ptr [0xb642064] 1
00fce304 mov byte ptr [0xb642069] 1
00fce30b mov eax dword ptr [edi + 4]
00fce30e push ecx
00fce30f shl eax 0xe
00fce312 add eax 0xb684c00
00fce317 push eax
00fce318 push dword ptr [edi + 4]
00fce31b push esi
00fce31c push 0x11b6830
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
