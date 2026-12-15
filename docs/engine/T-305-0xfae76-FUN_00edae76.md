# FUN_00edae76 (0xfae76)

- Ticket: T-305
- RVA: `0xfae76` / VA: `0xedae76`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 676 bytes, decoded 676 bytes, 167 instructions
- Body SHA256: `825d0dc962d8a64979a7cafabf759d0a2f9283bb8120370fa1b2fc547d323785`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-305-0xfae76.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfae76.txt`

<!-- procedure-contracts: 0xfae76 -->

## Observed static contract
- Direct callees observed: 0x2c5e30 (FUN_010a5e30), 0x2c6010 (FUN_010a6010), 0xfb8bf (FUN_00edb8bf), 0x11ddd1 (FUN_00efddd1), 0x117514 (FUN_00ef7514), 0xfb88c (FUN_00edb88c), 0x27fc72 (FUN_0105fc72), 0x27fcd0 (FUN_0105fcd0)
- Direct callers observed (1 total): 0x119c7f (FUN_00ef9c28)
- Branch census: `{"calls_direct": 11, "calls_indirect": 1, "jumps_conditional": 10, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: movss:33, mov:28, push:13, call:12, cmp:8, je:7, movsd:6, add:5, sub:5, xorps:4, movd:4, cvtdq2ps:4
- SSE/FPU mnemonics: addsd, cvtdq2ps, cvtps2pd, cvttss2si, movsd, movss, mulss, subsd, subss
- Stack memory operands: 43
- Image immediates referenced: 0x113363c, 0xedaf0d, 0xedaf0d, 0xedaf0d, 0xedaf8c, 0x12581e4, 0x12581e8, 0x12581ec

## Supported behavioral claims
This body a 167-instruction body over 676 retained bytes with 1 observed direct callers. Mnemonic profile: movss:33, mov:28, push:13, call:12, cmp:8, je:7, movsd:6, add:5. Branch census: {"calls_direct": 11, "calls_indirect": 1, "jumps_conditional": 10, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x2c5e30 (FUN_010a5e30), 0x2c6010 (FUN_010a6010), 0xfb8bf (FUN_00edb8bf), 0x11ddd1 (FUN_00efddd1), 0x117514 (FUN_00ef7514), 0xfb88c (FUN_00edb88c). Direct callers (sample): 0x119c7f (FUN_00ef9c28). SSE/FPU mnemonics: addsd, cvtdq2ps, cvtps2pd, cvttss2si, movsd, movss, mulss, subsd, subss. These are static observations from the retained linear decode of 0xfae76; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 167 instructions)
```asm
00edae76 push ebx
00edae77 mov ebx esp
00edae79 push ecx
00edae7a push ecx
00edae7b and esp 0xfffffff8
00edae7e add esp 4
00edae81 push ebp
00edae82 mov ebp dword ptr [ebx + 4]
00edae85 mov dword ptr [esp + 4] ebp
00edae89 mov ebp esp
00edae8b sub esp 0x38
00edae8e push esi
00edae8f mov esi dword ptr [0x13dc278]
00edae95 sub esi dword ptr [0x13dc270]
00edae9b push edi
00edae9c mov edi dword ptr [0x13dc27c]
00edaea2 sub edi dword ptr [0x13dc274]
00edaea8 sar esi 1
00edaeaa add esi dword ptr [0x13dc270]
00edaeb0 sar edi 1
00edaeb2 add edi dword ptr [0x13dc274]
00edaeb8 mov dword ptr [ebp - 4] ecx
00edaebb call dword ptr [0x113363c]
00edaec1 movss xmm0 dword ptr [0x13cb598]
00edaec9 and eax 0x7ff
00edaece mov dword ptr [ebp - 0x2c] eax
00edaed1 mov eax dword ptr [0x12fae50]
00edaed6 movss dword ptr [ebp - 0x34] xmm0
00edaedb cmp eax 1
00edaede je 0xedaf0d
00edaee0 cmp eax 2
00edaee3 je 0xedaf0d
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
