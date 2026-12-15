# FUN_0104bcfb (0x26bcfb)

- Ticket: T-295
- RVA: `0x26bcfb` / VA: `0x104bcfb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 386 bytes, decoded 386 bytes, 99 instructions
- Body SHA256: `05d72498eceaf0350337685ecd51de5b456954783b4abef92b94e3d99485a245`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-295-0x26bcfb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x26bcfb.txt`

<!-- procedure-contracts: 0x26bcfb -->

## Observed static contract
- Direct callees observed: 0x27254d (FUN_0105254d), 0x27254d (FUN_0105254d), 0x27254d (FUN_0105254d), 0x27254d (FUN_0105254d)
- Direct callers observed (1 total): 0x252ac5 (FUN_01032890)
- Branch census: `{"calls_direct": 4, "calls_indirect": 6, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:22, call:10, push:7, subss:6, movsd:6, fstp:6, pop:6, mov:5, cvtps2pd:5, maxss:5, lea:4, mulss:2
- SSE/FPU mnemonics: comiss, cvtps2pd, maxss, movsd, movss, mulss, subss
- Stack memory operands: 44
- Image immediates referenced: 0x105254d, 0x105254d, 0x105254d, 0x105254d, 0x11337dc, 0x11337dc, 0x11337dc, 0x11337dc

## Supported behavioral claims
This body a 99-instruction body over 386 retained bytes with 1 observed direct callers. Mnemonic profile: movss:22, call:10, push:7, subss:6, movsd:6, fstp:6, pop:6, mov:5. Branch census: {"calls_direct": 4, "calls_indirect": 6, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x27254d (FUN_0105254d), 0x27254d (FUN_0105254d), 0x27254d (FUN_0105254d), 0x27254d (FUN_0105254d). Direct callers (sample): 0x252ac5 (FUN_01032890). SSE/FPU mnemonics: comiss, cvtps2pd, maxss, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0x26bcfb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 99 instructions)
```asm
0104bcfb push ebp
0104bcfc mov ebp esp
0104bcfe sub esp 0x24
0104bd01 movss xmm1 dword ptr [0x12facd4]
0104bd09 mulss xmm1 dword ptr [0x12fa838]
0104bd11 push ebx
0104bd12 push esi
0104bd13 push edi
0104bd14 movss dword ptr [ebp - 0x20] xmm1
0104bd19 mov ebx edx
0104bd1b movss xmm1 dword ptr [0x12fa834]
0104bd23 mov edi ecx
0104bd25 mulss xmm1 dword ptr [0x12facd4]
0104bd2d movss dword ptr [ebp - 0x1c] xmm1
0104bd32 call 0x105254d
0104bd37 movaps xmm2 xmm0
0104bd3a lea edx [ebx + 1]
0104bd3d mov ecx edi
0104bd3f movss dword ptr [ebp - 0xc] xmm2
0104bd44 call 0x105254d
0104bd49 movaps xmm1 xmm0
0104bd4c lea edx [ebx + 1]
0104bd4f lea ecx [edi + 1]
0104bd52 movss dword ptr [ebp - 0x10] xmm1
0104bd57 call 0x105254d
0104bd5c mov edx ebx
0104bd5e movss dword ptr [ebp - 4] xmm0
0104bd63 lea ecx [edi + 1]
0104bd66 call 0x105254d
0104bd6b subss xmm1 xmm2
0104bd6f movss dword ptr [ebp - 8] xmm0
0104bd74 push ecx
```

## Acceptance
The per-RVA result in [acceptance-t295.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t295.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-295` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
