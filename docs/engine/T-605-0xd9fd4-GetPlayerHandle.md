# GetPlayerHandle (0xd9fd4)

- Ticket: T-605
- RVA: `0xd9fd4` / VA: `0xeb9fd4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 19 instructions
- Body SHA256: `ef2f0f9b79a06c8b94be8dc80f0277bd19045b7b88f0d6a1f4366afe88b9207b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd9fd4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd9fd4.txt`

<!-- procedure-contracts: 0xd9fd4 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (1 total): 0x1682fe (FUN_00f482f9)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 3}`
- Mnemonic profile: mov:5, pop:3, ret:3, jne:2, push:1, test:1, and:1, xor:1, call:1, cmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xeb9fe9, 0xdeb37d, 0xeb9fff

## Supported behavioral claims
A 19-instruction body over 56 retained bytes with 1 observed direct caller. Mnemonic profile: mov:5, pop:3, ret:3, jne:2, push:1, test:1, and:1, xor:1, call:1, cmp:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 3}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): 0x1682fe (FUN_00f482f9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd9fd4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00eb9fd4 push esi
00eb9fd5 mov esi dword ptr [0x126d8c8]
00eb9fdb test esi esi
00eb9fdd jne 0xeb9fe9
00eb9fdf and dword ptr [0xb6d8ba8] esi
00eb9fe5 xor eax eax
00eb9fe7 pop esi
00eb9fe8 ret
00eb9fe9 mov ecx dword ptr [0xb6d8ba8]
00eb9fef call 0xdeb37d
00eb9ff4 cmp eax esi
00eb9ff6 jne 0xeb9fff
00eb9ff8 mov eax dword ptr [0xb6d8ba8]
00eb9ffd pop esi
00eb9ffe ret
00eb9fff mov eax dword ptr [esi + 0x2e0]
00eba005 mov dword ptr [0xb6d8ba8] eax
00eba00a pop esi
00eba00b ret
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
