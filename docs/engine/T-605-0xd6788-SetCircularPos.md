# SetCircularPos (0xd6788)

- Ticket: T-605
- RVA: `0xd6788` / VA: `0xeb6788`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 80 bytes, decoded 80 bytes, 24 instructions
- Body SHA256: `e5bfd581e62ce5996a64102d542ab629ad791e61273d440e809a678c7e84ec5a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6788.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6788.txt`

<!-- procedure-contracts: 0xd6788 -->

## Observed static contract
- Direct callees observed: 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f), 0xcc6b (FUN_00decc6b)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: movss:6, push:3, mov:3, call:3, pop:3, mulss:2, addss:2, movaps:1, ret:1
- SSE/FPU mnemonics: addss, movss, mulss
- Stack memory operands: 6
- Image immediates referenced: 0x11172a0, 0x111727f, 0xdecc6b

## Supported behavioral claims
A 24-instruction body over 80 retained bytes with 0 observed direct callers. Mnemonic profile: movss:6, push:3, mov:3, call:3, pop:3, mulss:2, addss:2, movaps:1, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f), 0xcc6b (FUN_00decc6b). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, movss, mulss. These are static observations from the retained linear decode of 0xd6788; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00eb6788 push ebp
00eb6789 mov ebp esp
00eb678b movss xmm0 dword ptr [ebp + 0x10]
00eb6790 push esi
00eb6791 push edi
00eb6792 call 0x11172a0
00eb6797 mulss xmm0 dword ptr [ebp + 0xc]
00eb679c mov esi dword ptr [ebp + 8]
00eb679f mov edi dword ptr [ebp + 0x14]
00eb67a2 addss xmm0 dword ptr [esi]
00eb67a6 movss dword ptr [edi] xmm0
00eb67aa movss xmm0 dword ptr [ebp + 0x10]
00eb67af call 0x111727f
00eb67b4 mulss xmm0 dword ptr [ebp + 0xc]
00eb67b9 addss xmm0 dword ptr [esi + 8]
00eb67be movss dword ptr [edi + 8] xmm0
00eb67c3 movaps xmm1 xmm0
00eb67c6 movss xmm0 dword ptr [edi]
00eb67ca call 0xdecc6b
00eb67cf movss dword ptr [edi + 4] xmm0
00eb67d4 pop edi
00eb67d5 pop esi
00eb67d6 pop ebp
00eb67d7 ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
