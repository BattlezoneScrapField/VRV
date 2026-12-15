# FUN_00ed95fa (0xf95fa)

- Ticket: T-274
- RVA: `0xf95fa` / VA: `0xed95fa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 154 bytes, decoded 154 bytes, 61 instructions
- Body SHA256: `9ffbc09573902f8aece56e02273d988719a3d781ddecfb6c0a57e72f0f42da25`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-274-0xf95fa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf95fa.txt`

<!-- procedure-contracts: 0xf95fa -->

## Observed static contract
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0xf940f (FUN_00ed93d2)
- Branch census: `{"calls_direct": 1, "calls_indirect": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:15, mov:14, lea:4, call:4, and:4, shr:4, add:3, xor:2, test:2, je:2, movzx:2, sub:1
- SSE/FPU mnemonics: none
- Stack memory operands: 12
- Image immediates referenced: 0x123c034, 0x11331a0, 0xed9684, 0x11331a4, 0xed9684, 0x1192128, 0x11334dc, 0xed9687

## Supported behavioral claims
This body a 61-instruction body over 154 retained bytes with 1 observed direct callers. Mnemonic profile: push:15, mov:14, lea:4, call:4, and:4, shr:4, add:3, xor:2. Branch census: {"calls_direct": 1, "calls_indirect": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x72e4c (__security_check_cookie). Direct callers (sample): 0xf940f (FUN_00ed93d2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf95fa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 61 instructions)
```asm
00ed95fa push ebp
00ed95fb mov ebp esp
00ed95fd sub esp 0x14
00ed9600 mov eax dword ptr [0x123c034]
00ed9605 xor eax ebp
00ed9607 mov dword ptr [ebp - 4] eax
00ed960a mov eax dword ptr [ebp + 8]
00ed960d mov dword ptr [ebp - 0x14] eax
00ed9610 mov eax dword ptr [ebp + 0xc]
00ed9613 push esi
00ed9614 mov dword ptr [ebp - 0x10] eax
00ed9617 mov esi ecx
00ed9619 lea eax [ebp - 0x14]
00ed961c push eax
00ed961d push eax
00ed961e call dword ptr [0x11331a0]
00ed9624 test eax eax
00ed9626 je 0xed9684
00ed9628 lea eax [ebp - 8]
00ed962b push eax
00ed962c lea eax [ebp - 0xc]
00ed962f push eax
00ed9630 lea eax [ebp - 0x14]
00ed9633 push eax
00ed9634 call dword ptr [0x11331a4]
00ed963a test eax eax
00ed963c je 0xed9684
00ed963e movzx ecx word ptr [ebp - 8]
00ed9642 movzx edx word ptr [ebp - 0xc]
00ed9646 mov eax ecx
00ed9648 and eax 0x1f
00ed964b add eax eax
```

## Acceptance
The per-RVA result in [acceptance-t274.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t274.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-274` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
