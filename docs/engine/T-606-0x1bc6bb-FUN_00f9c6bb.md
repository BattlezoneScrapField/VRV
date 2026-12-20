# FUN_00f9c6bb (0x1bc6bb)

- Ticket: T-606
- RVA: `0x1bc6bb` / VA: `0xf9c6bb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 154 bytes, decoded 154 bytes, 47 instructions
- Body SHA256: `3a523be841c66833a9562717b4cd537cf5a63f5b75d1f626e023fabea1e5c35e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1bc6bb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bc6bb.txt`

<!-- procedure-contracts: 0x1bc6bb -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8), 0x74575 (memcpy), 0x74575 (memcpy)
- Direct callers observed (13 total): 0x1d0a3d (FUN_00fb096a), 0x1ddf56 (FUN_00fbde1a), 0x1ddf73 (FUN_00fbde1a), 0x1ddf8f (FUN_00fbde1a), 0x1ddf9d (FUN_00fbde1a), 0x1ddfab (FUN_00fbde1a), 0x1ddfb9 (FUN_00fbde1a), 0x1df6bd (FUN_00fbf4dd)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:13, lea:4, pop:4, call:3, cmp:2, add:2, jbe:1, cmovb:1, shl:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf9c718, 0x1190d44, 0x11abf3c, 0x11abf70, 0x110d6a8, 0xe54575, 0xe54575

## Supported behavioral claims
A 47-instruction body over 154 retained bytes with 13 observed direct callers. Mnemonic profile: mov:15, push:13, lea:4, pop:4, call:3, cmp:2, add:2, jbe:1, cmovb:1, shl:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8), 0x74575 (memcpy), 0x74575 (memcpy). Direct callers (sample): 0x1d0a3d (FUN_00fb096a), 0x1ddf56 (FUN_00fbde1a), 0x1ddf73 (FUN_00fbde1a), 0x1ddf8f (FUN_00fbde1a), 0x1ddf9d (FUN_00fbde1a), 0x1ddfab (FUN_00fbde1a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1bc6bb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 47 instructions)
```asm
00f9c6bb push ebp
00f9c6bc mov ebp esp
00f9c6be push ebx
00f9c6bf push esi
00f9c6c0 mov esi dword ptr [ebp + 8]
00f9c6c3 mov ebx ecx
00f9c6c5 push edi
00f9c6c6 mov edi 0x1000
00f9c6cb mov eax dword ptr [esi]
00f9c6cd cmp eax edi
00f9c6cf jbe 0xf9c718
00f9c6d1 mov dword ptr [0xb642060] 0x1190d44
00f9c6db mov dword ptr [0xb642058] 0x11abf3c
00f9c6e5 mov dword ptr [0xb64205c] 0x37
00f9c6ef mov dword ptr [0xb642064] 1
00f9c6f9 mov byte ptr [0xb642069] 1
00f9c700 push dword ptr [esi]
00f9c702 push 0x11abf70
00f9c707 push 0xb642054
00f9c70c call 0x110d6a8
00f9c711 mov eax dword ptr [esi]
00f9c713 add esp 0xc
00f9c716 cmp eax edi
00f9c718 cmovb edi eax
00f9c71b mov dword ptr [ebx] edi
00f9c71d mov eax dword ptr [esi + 4]
00f9c720 mov dword ptr [ebx + 4] eax
00f9c723 mov eax edi
00f9c725 shl eax 2
00f9c728 push eax
00f9c729 lea eax [esi + 8]
00f9c72c push eax
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
