# FUN_00edb11a (0xfb11a)

- Ticket: T-305
- RVA: `0xfb11a` / VA: `0xedb11a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 302 bytes, decoded 302 bytes, 76 instructions
- Body SHA256: `480bfdd440fd72028e65dba8d74d00cb4ce1f5c453d76bc34a942071ababf85f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-305-0xfb11a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfb11a.txt`

<!-- procedure-contracts: 0xfb11a -->

## Observed static contract
- Direct callees observed: 0x2c5e30 (FUN_010a5e30), 0x2c6010 (FUN_010a6010), 0xfb8bf (FUN_00edb8bf), 0x11ddd1 (FUN_00efddd1), 0xfb88c (FUN_00edb88c), 0xfb826 (FUN_00edb826), 0x2c5f50 (FUN_010a5f50), 0x2c5e30 (FUN_010a5e30)
- Direct callers observed (1 total): 0x115a66 (FUN_00ef540e)
- Branch census: `{"calls_direct": 9, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:26, call:9, mov:7, cmp:6, je:6, push:5, xorps:4, sub:2, xor:2, jmp:1, movaps:1, mulss:1
- SSE/FPU mnemonics: movss, mulss
- Stack memory operands: 18
- Image immediates referenced: 0xedb15a, 0xedb15a, 0xedb15a, 0xedb1d6, 0x12581e4, 0x12581e8, 0x12581ec, 0x12581f0

## Supported behavioral claims
This body a 76-instruction body over 302 retained bytes with 1 observed direct callers. Mnemonic profile: movss:26, call:9, mov:7, cmp:6, je:6, push:5, xorps:4, sub:2. Branch census: {"calls_direct": 9, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2c5e30 (FUN_010a5e30), 0x2c6010 (FUN_010a6010), 0xfb8bf (FUN_00edb8bf), 0x11ddd1 (FUN_00efddd1), 0xfb88c (FUN_00edb88c), 0xfb826 (FUN_00edb826). Direct callers (sample): 0x115a66 (FUN_00ef540e). SSE/FPU mnemonics: movss, mulss. These are static observations from the retained linear decode of 0xfb11a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 76 instructions)
```asm
00edb11a push ebp
00edb11b mov ebp esp
00edb11d mov eax dword ptr [0x12fae50]
00edb122 sub esp 0x1c
00edb125 push esi
00edb126 mov esi ecx
00edb128 cmp eax 1
00edb12b je 0xedb15a
00edb12d cmp eax 2
00edb130 je 0xedb15a
00edb132 cmp eax 3
00edb135 je 0xedb15a
00edb137 xorps xmm0 xmm0
00edb13a movss dword ptr [ebp - 0x10] xmm0
00edb13f movss dword ptr [ebp - 0x14] xmm0
00edb144 movss dword ptr [ebp - 0x18] xmm0
00edb149 movss dword ptr [ebp - 4] xmm0
00edb14e movss dword ptr [ebp - 8] xmm0
00edb153 movss dword ptr [ebp - 0xc] xmm0
00edb158 jmp 0xedb1d6
00edb15a movss xmm0 dword ptr [0x12581e4]
00edb162 xorps xmm2 xmm2
00edb165 movss dword ptr [ebp - 0xc] xmm0
00edb16a xorps xmm1 xmm1
00edb16d movss xmm0 dword ptr [0x12581e8]
00edb175 movss dword ptr [ebp - 8] xmm0
00edb17a movss xmm0 dword ptr [0x12581ec]
00edb182 movss dword ptr [ebp - 4] xmm0
00edb187 movss xmm0 dword ptr [0x12581f0]
00edb18f movss dword ptr [ebp - 0x18] xmm0
00edb194 movss xmm0 dword ptr [0x12581f4]
00edb19c movss dword ptr [ebp - 0x14] xmm0
```

## Acceptance
The per-RVA result in [acceptance-t305.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t305.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-305` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
