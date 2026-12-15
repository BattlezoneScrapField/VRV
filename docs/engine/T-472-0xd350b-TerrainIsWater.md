# TerrainIsWater (0xd350b)

- Ticket: T-472
- RVA: `0xd350b` / VA: `0xeb350b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 113 bytes, decoded 113 bytes, 26 instructions
- Body SHA256: `b70aa31037992934175aae44463ddabce385415ddee24724ac5595e93688cfd2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-472-0xd350b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd350b.txt`

<!-- procedure-contracts: 0xd350b -->

## Observed static contract
- Direct callees observed: 0x27098d (FUN_0105098d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: movsd:6, mov:3, movss:2, mulss:2, cvtps2pd:2, subsd:2, addsd:2, push:1, sub:1, call:1, shr:1, and:1
- SSE/FPU mnemonics: addsd, cvtps2pd, movsd, movss, mulss, subsd
- Stack memory operands: 6
- Image immediates referenced: 0x1246530, 0x1246538, 0x1246530, 0x1246538, 0x105098d

## Supported behavioral claims
A 26-instruction body over 113 retained bytes with 0 observed direct callers. Mnemonic profile: movsd:6, mov:3, movss:2, mulss:2, cvtps2pd:2, subsd:2, addsd:2, push:1, sub:1, call:1, shr:1, and:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x27098d (FUN_0105098d). Direct callers (sample): none observed. SSE/FPU mnemonics: addsd, cvtps2pd, movsd, movss, mulss, subsd. These are static observations from the retained linear decode of 0xd350b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00eb350b push ebp
00eb350c mov ebp esp
00eb350e sub esp 0x10
00eb3511 movss xmm0 dword ptr [0x12facd8]
00eb3519 mulss xmm0 dword ptr [ebp + 8]
00eb351e cvtps2pd xmm1 xmm0
00eb3521 movsd xmm0 qword ptr [0x1246530]
00eb3529 subsd xmm1 xmm0
00eb352d movsd xmm0 qword ptr [0x1246538]
00eb3535 addsd xmm0 xmm1
00eb3539 movsd qword ptr [ebp - 0x10] xmm0
00eb353e movss xmm0 dword ptr [0x12facd8]
00eb3546 mulss xmm0 dword ptr [ebp + 0xc]
00eb354b mov ecx dword ptr [ebp - 0x10]
00eb354e cvtps2pd xmm1 xmm0
00eb3551 movsd xmm0 qword ptr [0x1246530]
00eb3559 subsd xmm1 xmm0
00eb355d movsd xmm0 qword ptr [0x1246538]
00eb3565 addsd xmm0 xmm1
00eb3569 movsd qword ptr [ebp - 8] xmm0
00eb356e mov edx dword ptr [ebp - 8]
00eb3571 call 0x105098d
00eb3576 shr eax 1
00eb3578 and al 1
00eb357a leave
00eb357b ret
```

## Acceptance
The per-RVA result in [acceptance-t472.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t472.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-472` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
