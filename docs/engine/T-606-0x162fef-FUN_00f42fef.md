# FUN_00f42fef (0x162fef)

- Ticket: T-606
- RVA: `0x162fef` / VA: `0xf42fef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1873 bytes, decoded 1873 bytes, 398 instructions
- Body SHA256: `053790c48fbb6d440eb615d505919a694e80d93242d0ad9f409b8e0a3ed3541d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x162fef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x162fef.txt`

<!-- procedure-contracts: 0x162fef -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0x1da35 (FUN_00dfda35), 0x338053 (FUN_01118053), 0xcc6b (FUN_00decc6b), 0xf8b55 (FUN_00ed8b55), 0x271b54 (FUN_01051b54), 0x271b54 (FUN_01051b54), 0x271b54 (FUN_01051b54)
- Direct callers observed (1 total): 0x16376e (FUN_00f43740)
- Branch census: `{"calls_direct": 12, "calls_indirect": 3, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:113, mulss:84, addss:36, movaps:25, mov:24, subss:18, call:15, push:14, pop:13, lea:12, xorps:5, comiss:4
- SSE/FPU mnemonics: addss, comiss, cvtps2pd, minss, movsd, movss, mulss, subss
- Stack memory operands: 82
- Image immediates referenced: 0x123c034, 0xdeabb1, 0xdfda35, 0xf4308d, 0x11a0884, 0x1118053, 0xdecc6b, 0x11fd520

## Supported behavioral claims
A 398-instruction body over 1873 retained bytes with 1 observed direct caller. Mnemonic profile: movss:113, mulss:84, addss:36, movaps:25, mov:24, subss:18, call:15, push:14, pop:13, lea:12, xorps:5, comiss:4. Branch census: {"calls_direct": 12, "calls_indirect": 3, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1), 0x1da35 (FUN_00dfda35), 0x338053 (FUN_01118053), 0xcc6b (FUN_00decc6b), 0xf8b55 (FUN_00ed8b55), 0x271b54 (FUN_01051b54). Direct callers (sample): 0x16376e (FUN_00f43740). SSE/FPU mnemonics: addss, comiss, cvtps2pd, minss, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0x162fef; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 398 instructions)
```asm
00f42fef push ebp
00f42ff0 mov ebp esp
00f42ff2 and esp 0xfffffff8
00f42ff5 sub esp 0x70
00f42ff8 mov eax dword ptr [0x123c034]
00f42ffd xor eax esp
00f42fff mov dword ptr [esp + 0x6c] eax
00f43003 mov eax dword ptr [ebp + 8]
00f43006 push esi
00f43007 mov esi ecx
00f43009 mov dword ptr [esp + 0x2c] eax
00f4300d push edi
00f4300e movss xmm0 dword ptr [eax]
00f43012 movss dword ptr [esp + 0x14] xmm2
00f43018 mov eax dword ptr [esi + 0x478]
00f4301e or dword ptr [esi + 0xfc] 5
00f43025 movss dword ptr [esp + 0x2c] xmm0
00f4302b mov dword ptr [esp + 0x1c] eax
00f4302f call 0xdeabb1
00f43034 mov edi eax
00f43036 movss xmm1 dword ptr [edi + 0x38]
00f4303b movss xmm0 dword ptr [edi + 0x30]
00f43040 call 0xdfda35
00f43045 test al al
00f43047 jne 0xf4308d
00f43049 push 0x11a0884
00f4304e call 0x1118053
00f43053 and dword ptr [esi + 0x80] 0
00f4305a xorps xmm1 xmm1
00f4305d and dword ptr [esi + 0x88] 0
00f43064 xorps xmm0 xmm0
00f43067 pop ecx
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
