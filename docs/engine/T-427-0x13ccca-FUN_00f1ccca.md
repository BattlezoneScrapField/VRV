# FUN_00f1ccca (0x13ccca)

- Ticket: T-427
- RVA: `0x13ccca` / VA: `0xf1ccca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 241 bytes, decoded 241 bytes, 72 instructions
- Body SHA256: `401265900b4069177f2fcdfa3460095f616f58ca770700c225c302f5e5087330`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-427-0x13ccca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x13ccca.txt`

<!-- procedure-contracts: 0x13ccca -->

## Observed static contract
- Direct callees observed: 0x21af2d (FUN_00ffaf2d), 0x22f302 (FUN_0100f302)
- Direct callers observed (3 total): 0x1402ca (FUN_00f20282), 0x140a79 (FUN_00f20a3d), 0x140f5f (FUN_00f20f3f)
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 13, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:17, push:7, je:7, cmp:6, movss:5, call:4, test:4, jmp:4, comiss:3, jbe:3, pop:3, jne:2
- SSE/FPU mnemonics: comiss, movss
- Stack memory operands: 2
- Image immediates referenced: 0xf1cdb7, 0xffaf2d, 0xf1cd03, 0xf1cdb7, 0x123d734, 0xf1cd1d, 0x123d730, 0x123d740

## Supported behavioral claims
This body a 72-instruction body over 241 retained bytes with 3 observed direct callers. Mnemonic profile: mov:17, push:7, je:7, cmp:6, movss:5, call:4, test:4, jmp:4, comiss:3, jbe:3, pop:3, jne:2. Branch census: {"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 13, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x21af2d (FUN_00ffaf2d), 0x22f302 (FUN_0100f302). Direct callers (sample): 0x1402ca (FUN_00f20282), 0x140a79 (FUN_00f20a3d), 0x140f5f (FUN_00f20f3f). SSE/FPU mnemonics: comiss, movss. These are static observations from the retained linear decode of 0x13ccca; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 72 instructions)
```asm
00f1ccca push ebp
00f1cccb mov ebp esp
00f1cccd push ecx
00f1ccce push esi
00f1cccf mov esi ecx
00f1ccd1 movss dword ptr [ebp - 4] xmm1
00f1ccd6 push edi
00f1ccd7 mov eax dword ptr [esi]
00f1ccd9 mov edi dword ptr [esi + 0x478]
00f1ccdf call dword ptr [eax + 0xcc]
00f1cce5 test al al
00f1cce7 je 0xf1cdb7
00f1cced call 0xffaf2d
00f1ccf2 cmp eax 5
00f1ccf5 je 0xf1cd03
00f1ccf7 mov byte ptr [esi + 0x824] 1
00f1ccfe jmp 0xf1cdb7
00f1cd03 cmp dword ptr [0x123d734] 1
00f1cd0a je 0xf1cd1d
00f1cd0c mov eax dword ptr [0x123d730]
00f1cd11 cmp eax dword ptr [0x123d740]
00f1cd17 jne 0xf1cdb7
00f1cd1d movss xmm0 dword ptr [0x11fd178]
00f1cd25 movss xmm1 dword ptr [ebp - 4]
00f1cd2a push ebx
00f1cd2b xor ebx ebx
00f1cd2d comiss xmm0 xmm1
00f1cd30 jbe 0xf1cd3a
00f1cd32 mov eax dword ptr [edi + 0x1c78]
00f1cd38 jmp 0xf1cd66
00f1cd3a movss xmm0 dword ptr [0x11fd1a0]
00f1cd42 comiss xmm0 xmm1
```

## Acceptance
The per-RVA result in [acceptance-t427.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t427.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-427` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
