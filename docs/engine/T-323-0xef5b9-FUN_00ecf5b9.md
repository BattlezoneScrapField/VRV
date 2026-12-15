# FUN_00ecf5b9 (0xef5b9)

- Ticket: T-323
- RVA: `0xef5b9` / VA: `0xecf5b9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 71 bytes, decoded 71 bytes, 18 instructions
- Body SHA256: `180e305b1d6b37dd2751d6911d5188f690b03ce16e3a86a22eb567d6458609c0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-323-0xef5b9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xef5b9.txt`

<!-- procedure-contracts: 0xef5b9 -->

## Observed static contract
- Direct callees observed: 0xef630 (FUN_00ecf630), 0xf0f4f (FUN_00ed0f4f)
- Direct callers observed (1 total): 0xf392c (FUN_00ed382e)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: movss:3, push:2, call:2, pop:2, mov:1, test:1, jne:1, movaps:1, xor:1, maxss:1, or:1, minss:1
- SSE/FPU mnemonics: maxss, minss, movss
- Stack memory operands: 0
- Image immediates referenced: 0xecf630, 0xecf5fe, 0xed0f4f, 0x11fd04c, 0x11fd27c

## Supported behavioral claims
This body a 18-instruction body over 71 retained bytes with 1 observed direct callers. Mnemonic profile: movss:3, push:2, call:2, pop:2, mov:1, test:1, jne:1, movaps:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xef630 (FUN_00ecf630), 0xf0f4f (FUN_00ed0f4f). Direct callers (sample): 0xf392c (FUN_00ed382e). SSE/FPU mnemonics: maxss, minss, movss. These are static observations from the retained linear decode of 0xef5b9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00ecf5b9 push esi
00ecf5ba mov esi ecx
00ecf5bc call 0xecf630
00ecf5c1 test al al
00ecf5c3 jne 0xecf5fe
00ecf5c5 push 0
00ecf5c7 movaps xmm3 xmm1
00ecf5ca xor edx edx
00ecf5cc call 0xed0f4f
00ecf5d1 maxss xmm0 dword ptr [0x11fd04c]
00ecf5d9 or dword ptr [esi + 0x7c] 0x40
00ecf5dd pop ecx
00ecf5de minss xmm0 dword ptr [0x11fd27c]
00ecf5e6 movss dword ptr [esi + 0x94] xmm0
00ecf5ee movss dword ptr [esi + 0x90] xmm0
00ecf5f6 movss dword ptr [esi + 0xb0] xmm0
00ecf5fe pop esi
00ecf5ff ret
```

## Acceptance
The per-RVA result in [acceptance-t323.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t323.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-323` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
