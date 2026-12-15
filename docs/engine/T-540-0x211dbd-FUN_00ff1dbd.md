# FUN_00ff1dbd (0x211dbd)

- Ticket: T-540
- RVA: `0x211dbd` / VA: `0xff1dbd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 184 bytes, decoded 184 bytes, 52 instructions
- Body SHA256: `4ebcbe1185dab30978014647a3fb0e7a7be47fd5b33e8c701b2e3f9519be87b1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-540-0x211dbd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x211dbd.txt`

<!-- procedure-contracts: 0x211dbd -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x138180 (FUN_00f17db4), 0x163795 (FUN_00f43740), 0x18ea18 (FUN_00f6e92d)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mulss:9, push:5, movss:5, movaps:5, mov:4, addss:4, subss:3, pop:3, comiss:2, jbe:2, cvtps2pd:1, movsd:1
- SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss, subss
- Stack memory operands: 3
- Image immediates referenced: 0x11337dc, 0xff1e5e, 0xff1e6b, 0xff1e6b

## Supported behavioral claims
A 52-instruction body over 184 retained bytes with 3 observed direct callers. Mnemonic profile: mulss:9, push:5, movss:5, movaps:5, mov:4, addss:4, subss:3, pop:3, comiss:2, jbe:2, cvtps2pd:1, movsd:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x138180 (FUN_00f17db4), 0x163795 (FUN_00f43740), 0x18ea18 (FUN_00f6e92d). SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0x211dbd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 52 instructions)
```asm
00ff1dbd push ebp
00ff1dbe mov ebp esp
00ff1dc0 push ecx
00ff1dc1 push esi
00ff1dc2 mov esi ecx
00ff1dc4 push ecx
00ff1dc5 push ecx
00ff1dc6 mov eax dword ptr [esi + 0x10]
00ff1dc9 movss xmm4 dword ptr [eax + 0x324]
00ff1dd1 movss xmm2 dword ptr [eax + 0x320]
00ff1dd9 movaps xmm1 xmm4
00ff1ddc mulss xmm1 dword ptr [eax + 0x64]
00ff1de1 movaps xmm0 xmm2
00ff1de4 mulss xmm0 dword ptr [eax + 0x60]
00ff1de9 movss xmm3 dword ptr [eax + 0x328]
00ff1df1 addss xmm1 xmm0
00ff1df5 movaps xmm0 xmm3
00ff1df8 mulss xmm0 dword ptr [eax + 0x68]
00ff1dfd addss xmm1 xmm0
00ff1e01 movaps xmm0 xmm1
00ff1e04 mulss xmm0 dword ptr [eax + 0x60]
00ff1e09 subss xmm2 xmm0
00ff1e0d movaps xmm0 xmm1
00ff1e10 mulss xmm0 dword ptr [eax + 0x64]
00ff1e15 mulss xmm1 dword ptr [eax + 0x68]
00ff1e1a subss xmm4 xmm0
00ff1e1e mulss xmm2 xmm2
00ff1e22 subss xmm3 xmm1
00ff1e26 mulss xmm4 xmm4
00ff1e2a mulss xmm3 xmm3
00ff1e2e addss xmm4 xmm2
00ff1e32 addss xmm4 xmm3
```

## Acceptance
The per-RVA result in [acceptance-t540.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t540.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-540` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
