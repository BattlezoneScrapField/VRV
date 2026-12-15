# FUN_00f6db2a (0x18db2a)

- Ticket: T-278
- RVA: `0x18db2a` / VA: `0xf6db2a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 710 bytes, decoded 710 bytes, 170 instructions
- Body SHA256: `04becd9b20dc6b0bbc917feeb340fb956f2a98a1ee28b0dca95ce728fb0d18e9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-278-0x18db2a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18db2a.txt`

<!-- procedure-contracts: 0x18db2a -->

## Observed static contract
- Direct callees observed: 0x1556d8 (FUN_00f356d8), 0xf3a43 (FUN_00ed3a43), 0xf36c4 (FUN_00ed36c4), 0x7458d (memset), 0x10a16 (FUN_00df0a16), 0x109ec (FUN_00df09ec), 0xf314a (FUN_00ed314a), 0xf382e (FUN_00ed382e)
- Direct callers observed (1 total): 0x18e917 (FUN_00f6e8f4)
- Branch census: `{"calls_direct": 13, "calls_indirect": 4, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:31, push:20, movss:18, call:17, pop:12, addss:8, je:7, test:7, lea:7, mulss:7, cmp:4, fstp:4
- SSE/FPU mnemonics: addss, cvtps2pd, movsd, movss, mulss, subss
- Stack memory operands: 27
- Image immediates referenced: 0x123c034, 0x123d734, 0xf6db69, 0x123d730, 0xf6dddb, 0xf6dbb7, 0xf356d8, 0xf6dbb7

## Supported behavioral claims
This body a 170-instruction body over 710 retained bytes with 1 observed direct callers. Mnemonic profile: mov:31, push:20, movss:18, call:17, pop:12, addss:8, je:7, test:7. Branch census: {"calls_direct": 13, "calls_indirect": 4, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1556d8 (FUN_00f356d8), 0xf3a43 (FUN_00ed3a43), 0xf36c4 (FUN_00ed36c4), 0x7458d (memset), 0x10a16 (FUN_00df0a16), 0x109ec (FUN_00df09ec). Direct callers (sample): 0x18e917 (FUN_00f6e8f4). SSE/FPU mnemonics: addss, cvtps2pd, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0x18db2a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 170 instructions)
```asm
00f6db2a push ebx
00f6db2b mov ebx esp
00f6db2d push ecx
00f6db2e push ecx
00f6db2f and esp 0xfffffff8
00f6db32 add esp 4
00f6db35 push ebp
00f6db36 mov ebp dword ptr [ebx + 4]
00f6db39 mov dword ptr [esp + 4] ebp
00f6db3d mov ebp esp
00f6db3f sub esp 0xa8
00f6db45 mov eax dword ptr [0x123c034]
00f6db4a xor eax ebp
00f6db4c mov dword ptr [ebp - 4] eax
00f6db4f cmp dword ptr [0x123d734] 1
00f6db56 push esi
00f6db57 push edi
00f6db58 mov esi ecx
00f6db5a jle 0xf6db69
00f6db5c cmp dword ptr [0x123d730] 0
00f6db63 je 0xf6dddb
00f6db69 mov ecx dword ptr [esi + 0x478]
00f6db6f mov eax dword ptr [ebx + 8]
00f6db72 mov dword ptr [ebp - 0x9c] ecx
00f6db78 cmp byte ptr [ecx + 0x33b7] 0
00f6db7f movss xmm0 dword ptr [eax]
00f6db83 movss dword ptr [ebp - 0xa0] xmm0
00f6db8b je 0xf6dbb7
00f6db8d mov ecx esi
00f6db8f call 0xf356d8
00f6db94 test al al
00f6db96 jne 0xf6dbb7
```

## Acceptance
The per-RVA result in [acceptance-t278.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t278.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-278` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
