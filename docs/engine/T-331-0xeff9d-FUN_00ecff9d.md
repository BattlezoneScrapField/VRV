# FUN_00ecff9d (0xeff9d)

- Ticket: T-331
- RVA: `0xeff9d` / VA: `0xecff9d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 521 bytes, decoded 521 bytes, 110 instructions
- Body SHA256: `aba3000d3c7ec40f9878709d826537127df159f148336a5df8c2ff861eb58ccc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xeff9d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeff9d.txt`

<!-- procedure-contracts: 0xeff9d -->

## Observed static contract
- Direct callees observed: 0xf2fc5 (FUN_00ed2fc5)
- Direct callers observed (1 total): 0xf2065 (FUN_00ed1fe9)
- Branch census: `{"calls_direct": 1, "calls_indirect": 4, "jumps_conditional": 12, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: movss:34, push:11, pop:9, mov:6, cmp:5, call:5, je:4, cvtps2pd:4, movsd:4, fstp:4, comiss:4, test:3
- SSE/FPU mnemonics: comiss, cvtps2pd, movsd, movss
- Stack memory operands: 12
- Image immediates referenced: 0xed01a3, 0xed01a3, 0xed01a3, 0xed0052, 0x11337dc, 0x11fd0a0, 0xed0052, 0x11337dc

## Supported behavioral claims
This body a 110-instruction body over 521 retained bytes with 1 observed direct callers. Mnemonic profile: movss:34, push:11, pop:9, mov:6, cmp:5, call:5, je:4, cvtps2pd:4. Branch census: {"calls_direct": 1, "calls_indirect": 4, "jumps_conditional": 12, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xf2fc5 (FUN_00ed2fc5). Direct callers (sample): 0xf2065 (FUN_00ed1fe9). SSE/FPU mnemonics: comiss, cvtps2pd, movsd, movss. These are static observations from the retained linear decode of 0xeff9d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 110 instructions)
```asm
00ecff9d push ebp
00ecff9e mov ebp esp
00ecffa0 push ecx
00ecffa1 cmp dword ptr [0x126ac68] 0
00ecffa8 push esi
00ecffa9 mov esi ecx
00ecffab je 0xed01a3
00ecffb1 test esi esi
00ecffb3 je 0xed01a3
00ecffb9 cmp dword ptr [esi + 0x1c] 0
00ecffbd jl 0xed01a3
00ecffc3 cmp dword ptr [esi + 4] 0
00ecffc7 jne 0xed0052
00ecffcd movss xmm0 dword ptr [esi + 0xc8]
00ecffd5 cvtps2pd xmm0 xmm0
00ecffd8 push ecx
00ecffd9 push ecx
00ecffda movsd qword ptr [esp] xmm0
00ecffdf call dword ptr [0x11337dc]
00ecffe5 movss xmm0 dword ptr [0x11fd0a0]
00ecffed fstp dword ptr [ebp - 4]
00ecfff0 comiss xmm0 dword ptr [ebp - 4]
00ecfff4 pop ecx
00ecfff5 pop ecx
00ecfff6 jbe 0xed0052
00ecfff8 movss xmm0 dword ptr [esi + 0xcc]
00ed0000 cvtps2pd xmm0 xmm0
00ed0003 push ecx
00ed0004 push ecx
00ed0005 movsd qword ptr [esp] xmm0
00ed000a call dword ptr [0x11337dc]
00ed0010 movss xmm0 dword ptr [0x11fd0a0]
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
