# FUN_00f8f3ab (0x1af3ab)

- Ticket: T-332
- RVA: `0x1af3ab` / VA: `0xf8f3ab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 710 bytes, decoded 710 bytes, 210 instructions
- Body SHA256: `78f81c756b1b6685804ee0dfc0629ff5dfe3c4d653ae0c66b951a8dc4252a9ce`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x1af3ab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1af3ab.txt`

<!-- procedure-contracts: 0x1af3ab -->

## Observed static contract
- Direct callees observed: 0x1af796 (FUN_00f8f796), 0x2c7410 (FUN_010a7410), 0x2cd5a0 (FUN_010ad5a0), 0x2c7680 (FUN_010a7680), 0x2701fb (FUN_010501fb), 0x2c76c0 (FUN_010a76c0), 0x32df68 (FUN_0110df68), 0x2c93c0 (FUN_010a93c0)
- Direct callers observed (1 total): 0x1ae98f (FUN_00f8e97a)
- Branch census: `{"calls_direct": 12, "jumps_conditional": 9, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:49, push:27, movss:22, call:12, pop:10, lea:9, xorps:8, cvtsi2ss:8, mulss:8, subss:8, addss:6, je:5
- SSE/FPU mnemonics: addss, divss, movss, mulss, subss
- Stack memory operands: 51
- Image immediates referenced: 0xf8f796, 0x10a7410, 0xf8f66d, 0x10ad5a0, 0xf8f66d, 0xf8f66d, 0x10a7680, 0xf8f66d

## Supported behavioral claims
This body a 210-instruction body over 710 retained bytes with 1 observed direct callers. Mnemonic profile: mov:49, push:27, movss:22, call:12, pop:10, lea:9, xorps:8, cvtsi2ss:8. Branch census: {"calls_direct": 12, "jumps_conditional": 9, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1af796 (FUN_00f8f796), 0x2c7410 (FUN_010a7410), 0x2cd5a0 (FUN_010ad5a0), 0x2c7680 (FUN_010a7680), 0x2701fb (FUN_010501fb), 0x2c76c0 (FUN_010a76c0). Direct callers (sample): 0x1ae98f (FUN_00f8e97a). SSE/FPU mnemonics: addss, divss, movss, mulss, subss. These are static observations from the retained linear decode of 0x1af3ab; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 210 instructions)
```asm
00f8f3ab push ebp
00f8f3ac mov ebp esp
00f8f3ae sub esp 0x40
00f8f3b1 push esi
00f8f3b2 push edi
00f8f3b3 lea eax [ebp - 8]
00f8f3b6 push eax
00f8f3b7 lea eax [ebp - 4]
00f8f3ba push eax
00f8f3bb lea edx [ebp - 0x20]
00f8f3be lea ecx [ebp - 0xc]
00f8f3c1 call 0xf8f796
00f8f3c6 mov edx dword ptr [ebp - 4]
00f8f3c9 sub edx dword ptr [ebp - 0xc]
00f8f3cc pop ecx
00f8f3cd pop ecx
00f8f3ce lea edi [edx*4 + 4]
00f8f3d5 mov ecx edi
00f8f3d7 mov dword ptr [ebp - 0x3c] edi
00f8f3da call 0x10a7410
00f8f3df test al al
00f8f3e1 je 0xf8f66d
00f8f3e7 lea eax [edx + 1]
00f8f3ea imul ecx eax 6
00f8f3ed call 0x10ad5a0
00f8f3f2 test al al
00f8f3f4 je 0xf8f66d
00f8f3fa mov esi dword ptr [ebp - 0x20]
00f8f3fd xorps xmm0 xmm0
00f8f400 mov eax dword ptr [0x129a174]
00f8f405 xorps xmm4 xmm4
00f8f408 cvtsi2ss xmm4 dword ptr [ebp - 4]
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
