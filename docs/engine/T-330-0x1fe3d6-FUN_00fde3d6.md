# FUN_00fde3d6 (0x1fe3d6)

- Ticket: T-330
- RVA: `0x1fe3d6` / VA: `0xfde3d6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 142 bytes, decoded 142 bytes, 39 instructions
- Body SHA256: `6b302ec1496239f1c7cf0b334d8791256bf9a230db402f41826fe931da889246`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1fe3d6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fe3d6.txt`

<!-- procedure-contracts: 0x1fe3d6 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x1f9f61 (FUN_00fd9f61), 0x16aad6 (FUN_00f4aad6), 0x16b0a5 (FUN_00f4b0a5), 0x205285 (FUN_00fe5285), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x1fe3be (unnamed)
- Branch census: `{"calls_direct": 6, "returns": 1}`
- Mnemonic profile: mov:14, push:9, call:6, pop:4, lea:2, movss:2, xor:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 5
- Image immediates referenced: 0x1125c4c, 0xe539f5, 0xfd9f61, 0x11b8db8, 0xf4aad6, 0xf4b0a5, 0xfe5285, 0xe539be

## Supported behavioral claims
This body a 39-instruction body over 142 retained bytes with 1 observed direct callers. Mnemonic profile: mov:14, push:9, call:6, pop:4, lea:2, movss:2, xor:1, ret:1. Branch census: {"calls_direct": 6, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x1f9f61 (FUN_00fd9f61), 0x16aad6 (FUN_00f4aad6), 0x16b0a5 (FUN_00f4b0a5), 0x205285 (FUN_00fe5285), 0x739be (__EH_epilog3). Direct callers (sample): 0x1fe3be (unnamed). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x1fe3d6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00fde3d6 push 4
00fde3d8 mov eax 0x1125c4c
00fde3dd call 0xe539f5
00fde3e2 mov edi ecx
00fde3e4 mov dword ptr [ebp - 0x10] edi
00fde3e7 push dword ptr [ebp + 0xc]
00fde3ea mov esi dword ptr [ebp + 8]
00fde3ed push esi
00fde3ee call 0xfd9f61
00fde3f3 xor ecx ecx
00fde3f5 lea eax [edi + 0x7e0]
00fde3fb mov dword ptr [ebp - 4] ecx
00fde3fe mov edx 0xec9e332b
00fde403 mov dword ptr [edi] 0x11b8db8
00fde409 mov dword ptr [eax] ecx
00fde40b mov dword ptr [eax + 4] ecx
00fde40e push dword ptr [esi + 0x7e0]
00fde414 mov ecx dword ptr [edi + 0xac]
00fde41a push eax
00fde41b push 0xf3b792b5
00fde420 call 0xf4aad6
00fde425 movss xmm0 dword ptr [esi + 0x7e4]
00fde42d lea eax [edi + 0x7e4]
00fde433 pop ecx
00fde434 pop ecx
00fde435 mov ecx dword ptr [edi + 0xac]
00fde43b mov edx 0xec9e332b
00fde440 movss dword ptr [esp] xmm0
00fde445 push eax
00fde446 push 0x6be4ae5d
00fde44b call 0xf4b0a5
00fde450 pop ecx
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
