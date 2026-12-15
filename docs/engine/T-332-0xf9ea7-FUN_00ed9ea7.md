# FUN_00ed9ea7 (0xf9ea7)

- Ticket: T-332
- RVA: `0xf9ea7` / VA: `0xed9ea7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 172 bytes, decoded 172 bytes, 52 instructions
- Body SHA256: `af435968cf6a7198dc65082ec4bfe539a663c8fd421593d75dc86bf621c2dfcb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xf9ea7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf9ea7.txt`

<!-- procedure-contracts: 0xf9ea7 -->

## Observed static contract
- Direct callees observed: 0x25e3e5 (FUN_0103e3e5), 0x268428 (FUN_01048428), 0x26735e (FUN_0104735e), 0xf9f53 (FUN_00ed9f53), 0x25e83c (FUN_0103e83c), 0xfa78b (FUN_00eda78b), 0x2c8fa0 (FUN_010a8fa0)
- Direct callers observed (3 total): 0xfbaf5 (FUN_00edb8f8), 0x1b77ae (FUN_00f97386), 0x1ba844 (FUN_00f99e70)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 14, "returns": 1}`
- Mnemonic profile: test:11, mov:7, je:7, call:7, jle:5, push:4, cmp:3, pop:3, jne:2, movss:1, xor:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 0
- Image immediates referenced: 0xed9ec0, 0xed9f4f, 0xed9f4f, 0xed9edf, 0xed9edf, 0x103e3e5, 0xed9f03, 0xed9ef4

## Supported behavioral claims
This body a 52-instruction body over 172 retained bytes with 3 observed direct callers. Mnemonic profile: test:11, mov:7, je:7, call:7, jle:5, push:4, cmp:3, pop:3. Branch census: {"calls_direct": 7, "jumps_conditional": 14, "returns": 1}. Resolved callees (sample): 0x25e3e5 (FUN_0103e3e5), 0x268428 (FUN_01048428), 0x26735e (FUN_0104735e), 0xf9f53 (FUN_00ed9f53), 0x25e83c (FUN_0103e83c), 0xfa78b (FUN_00eda78b). Direct callers (sample): 0xfbaf5 (FUN_00edb8f8), 0x1b77ae (FUN_00f97386), 0x1ba844 (FUN_00f99e70). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xf9ea7; no runtime behavior is claimed.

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
00ed9ea7 push ecx
00ed9ea8 mov eax dword ptr [0x12fae50]
00ed9ead push esi
00ed9eae mov esi ecx
00ed9eb0 push edi
00ed9eb1 mov edi edx
00ed9eb3 test eax eax
00ed9eb5 je 0xed9ec0
00ed9eb7 cmp eax 4
00ed9eba jne 0xed9f4f
00ed9ec0 test byte ptr [0x16bbaf0] 2
00ed9ec7 jne 0xed9f4f
00ed9ecd test edi edi
00ed9ecf jle 0xed9edf
00ed9ed1 test byte ptr [0x629f4d8] 1
00ed9ed8 je 0xed9edf
00ed9eda call 0x103e3e5
00ed9edf cmp edi 1
00ed9ee2 jle 0xed9f03
00ed9ee4 test byte ptr [0x629f4d8] 0x10
00ed9eeb je 0xed9ef4
00ed9eed mov ecx esi
00ed9eef call 0x1048428
00ed9ef4 test byte ptr [0x629f4d8] 2
00ed9efb je 0xed9f03
00ed9efd push esi
00ed9efe call 0x104735e
00ed9f03 test edi edi
00ed9f05 jle 0xed9f1f
00ed9f07 test byte ptr [0x629f4d8] 4
00ed9f0e je 0xed9f1f
00ed9f10 movss xmm1 dword ptr [0x629f480]
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
