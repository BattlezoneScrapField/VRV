# FUN_00ea05fa (0xc05fa)

- Ticket: T-336
- RVA: `0xc05fa` / VA: `0xea05fa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 147 bytes, decoded 147 bytes, 53 instructions
- Body SHA256: `83e0a24e1729e3e26dea551aa81fdbbd7b875fbcd60367ab96562bfce364e838`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xc05fa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc05fa.txt`

<!-- procedure-contracts: 0xc05fa -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xc0876 (FUN_00ea0876), 0xef0f (FUN_00deef0f)
- Direct callers observed (2 total): 0xc09ea (FUN_00ea0915), 0xc0a61 (FUN_00ea0915)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:13, push:8, cmp:4, call:3, test:3, je:3, jne:3, pop:3, lea:2, jmp:2, jl:1, movss:1
- SSE/FPU mnemonics: addss, cvttss2si, movss, mulss
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xea0673, 0xea0689, 0x11fd478, 0x11fd1d4, 0xea0673, 0xea067a, 0xea066c

## Supported behavioral claims
This body a 53-instruction body over 147 retained bytes with 2 observed direct callers. Mnemonic profile: mov:13, push:8, cmp:4, call:3, test:3, je:3, jne:3, pop:3. Branch census: {"calls_direct": 3, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xc0876 (FUN_00ea0876), 0xef0f (FUN_00deef0f). Direct callers (sample): 0xc09ea (FUN_00ea0915), 0xc0a61 (FUN_00ea0915). SSE/FPU mnemonics: addss, cvttss2si, movss, mulss. These are static observations from the retained linear decode of 0xc05fa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 53 instructions)
```asm
00ea05fa push ebp
00ea05fb mov ebp esp
00ea05fd push ecx
00ea05fe push ebx
00ea05ff push esi
00ea0600 mov esi ecx
00ea0602 push edi
00ea0603 mov ecx dword ptr [esi + 0x158]
00ea0609 call 0xdeb37d
00ea060e mov edi eax
00ea0610 test edi edi
00ea0612 je 0xea0673
00ea0614 mov eax dword ptr [0x12a8e18]
00ea0619 mov ecx dword ptr [eax + 0x60]
00ea061c cmp ecx dword ptr [esi + 0xd4]
00ea0622 jl 0xea0689
00ea0624 movss xmm0 dword ptr [eax + 0xc8]
00ea062c mulss xmm0 dword ptr [0x11fd478]
00ea0634 mov ebx dword ptr [esi + 0x9c]
00ea063a addss xmm0 dword ptr [0x11fd1d4]
00ea0642 cvttss2si eax xmm0
00ea0646 add eax ecx
00ea0648 mov dword ptr [esi + 0xd4] eax
00ea064e mov eax dword ptr [ebx + 8]
00ea0651 mov esi dword ptr [eax]
00ea0653 cmp esi eax
00ea0655 je 0xea0673
00ea0657 mov eax dword ptr [esi + 8]
00ea065a test eax eax
00ea065c je 0xea067a
00ea065e cmp eax edi
00ea0660 jne 0xea066c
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
