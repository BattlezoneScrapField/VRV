# FUN_0104abbf (0x26abbf)

- Ticket: T-295
- RVA: `0x26abbf` / VA: `0x104abbf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 669 bytes, decoded 669 bytes, 166 instructions
- Body SHA256: `15ada4b2a7ac09457b9fae813c694a95e9c9b1c206b74456928b8b944a0fe67f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-295-0x26abbf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x26abbf.txt`

<!-- procedure-contracts: 0x26abbf -->

## Observed static contract
- Direct callees observed: 0x26ba2d (FUN_0104ba2d), 0x27254d (FUN_0105254d), 0x27254d (FUN_0105254d), 0x27254d (FUN_0105254d), 0x27254d (FUN_0105254d), 0x2622e0 (FUN_010422e0)
- Direct callers observed (3 total): 0x26aba5 (FUN_0104ab8e), 0x26e0d5 (FUN_0104bf7a), 0x26e78b (FUN_0104bf7a)
- Branch census: `{"calls_direct": 6, "calls_indirect": 6, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:28, mov:22, call:12, push:9, maxss:8, lea:6, subss:6, movsd:6, fstp:6, pop:6, cvtps2pd:5, inc:5
- SSE/FPU mnemonics: comiss, cvtps2pd, maxss, minss, movsd, movss, mulss, subss
- Stack memory operands: 61
- Image immediates referenced: 0x104ba2d, 0x105254d, 0x105254d, 0x105254d, 0x105254d, 0x11337dc, 0x11337dc, 0x11337dc

## Supported behavioral claims
This body a 166-instruction body over 669 retained bytes with 3 observed direct callers. Mnemonic profile: movss:28, mov:22, call:12, push:9, maxss:8, lea:6, subss:6, movsd:6. Branch census: {"calls_direct": 6, "calls_indirect": 6, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x26ba2d (FUN_0104ba2d), 0x27254d (FUN_0105254d), 0x27254d (FUN_0105254d), 0x27254d (FUN_0105254d), 0x27254d (FUN_0105254d), 0x2622e0 (FUN_010422e0). Direct callers (sample): 0x26aba5 (FUN_0104ab8e), 0x26e0d5 (FUN_0104bf7a), 0x26e78b (FUN_0104bf7a). SSE/FPU mnemonics: comiss, cvtps2pd, maxss, minss, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0x26abbf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 166 instructions)
```asm
0104abbf push ebp
0104abc0 mov ebp esp
0104abc2 and esp 0xfffffff8
0104abc5 sub esp 0x34
0104abc8 push ebx
0104abc9 push esi
0104abca mov ebx ecx
0104abcc push edi
0104abcd mov edi edx
0104abcf mov dword ptr [esp + 0x24] ebx
0104abd3 call 0x104ba2d
0104abd8 movss xmm1 dword ptr [0x12facd4]
0104abe0 lea ecx [ebx - 0x800]
0104abe6 mulss xmm1 dword ptr [0x12fa838]
0104abee mov dword ptr [esp + 0x3c] eax
0104abf2 lea eax [edi - 0x800]
0104abf8 sar eax 4
0104abfb movzx esi al
0104abfe sar ecx 4
0104ac01 movss dword ptr [esp + 0x34] xmm1
0104ac07 movss xmm1 dword ptr [0x12fa834]
0104ac0f mulss xmm1 dword ptr [0x12facd4]
0104ac17 shl esi 8
0104ac1a and dword ptr [esp + 0x20] 0
0104ac1f movzx ecx cl
0104ac22 movss dword ptr [esp + 0x30] xmm1
0104ac28 movzx eax byte ptr [esi + ecx + 0x13bb580]
0104ac30 mov dword ptr [esp + 0x38] eax
0104ac34 mov eax dword ptr [esp + 0x24]
0104ac38 xor ebx ebx
0104ac3a mov dword ptr [esp + 0x1c] eax
0104ac3e mov edx edi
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
