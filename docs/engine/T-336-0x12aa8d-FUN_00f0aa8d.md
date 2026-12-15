# FUN_00f0aa8d (0x12aa8d)

- Ticket: T-336
- RVA: `0x12aa8d` / VA: `0xf0aa8d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 134 bytes, decoded 134 bytes, 45 instructions
- Body SHA256: `24d2c90cccb779a88f5f085012d516d81f3143df9123487bf913a8b1bb593f6b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x12aa8d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x12aa8d.txt`

<!-- procedure-contracts: 0x12aa8d -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x155399 (FUN_00f35399), 0x1551da (FUN_00f351da), 0x155413 (FUN_00f35413)
- Direct callers observed (4 total): 0x12a786 (FUN_00f0a750), 0x12ad4a (unnamed), 0x12ada7 (unnamed), 0x12b541 (FUN_00f0b422)
- Branch census: `{"calls_direct": 4, "calls_indirect": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:10, push:7, call:6, pop:5, je:3, and:3, test:2, movzx:1, cmp:1, bts:1, jmp:1, btr:1
- SSE/FPU mnemonics: cvtps2pd, movsd, movss
- Stack memory operands: 3
- Image immediates referenced: 0xf36c88, 0xf0ab0d, 0xf0aac0, 0xf0aac3, 0xf35399, 0xf351da, 0x11337c0, 0xf0aafe

## Supported behavioral claims
This body a 45-instruction body over 134 retained bytes with 4 observed direct callers. Mnemonic profile: mov:10, push:7, call:6, pop:5, je:3, and:3, test:2, movzx:1. Branch census: {"calls_direct": 4, "calls_indirect": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x155399 (FUN_00f35399), 0x1551da (FUN_00f351da), 0x155413 (FUN_00f35413). Direct callers (sample): 0x12a786 (FUN_00f0a750), 0x12ad4a (unnamed), 0x12ada7 (unnamed), 0x12b541 (FUN_00f0b422). SSE/FPU mnemonics: cvtps2pd, movsd, movss. These are static observations from the retained linear decode of 0x12aa8d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 45 instructions)
```asm
00f0aa8d push ebp
00f0aa8e mov ebp esp
00f0aa90 push esi
00f0aa91 push edi
00f0aa92 mov edi ecx
00f0aa94 mov ecx dword ptr [edi + 0x894]
00f0aa9a call 0xf36c88
00f0aa9f mov esi eax
00f0aaa1 test esi esi
00f0aaa3 je 0xf0ab0d
00f0aaa5 mov ecx dword ptr [edi + 0x2e8]
00f0aaab movzx eax word ptr [esi + 0x4a8]
00f0aab2 and ecx 0xf
00f0aab5 cmp byte ptr [ebp + 8] 0
00f0aab9 je 0xf0aac0
00f0aabb bts eax ecx
00f0aabe jmp 0xf0aac3
00f0aac0 btr eax ecx
00f0aac3 push eax
00f0aac4 mov ecx esi
00f0aac6 call 0xf35399
00f0aacb mov ecx esi
00f0aacd call 0xf351da
00f0aad2 movss xmm0 dword ptr [esi + 0x560]
00f0aada and dword ptr [esi + 0x564] 0
00f0aae1 cvtps2pd xmm0 xmm0
00f0aae4 push ecx
00f0aae5 push ecx
00f0aae6 movsd qword ptr [esp] xmm0
00f0aaeb call dword ptr [0x11337c0]
00f0aaf1 pop ecx
00f0aaf2 pop ecx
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
