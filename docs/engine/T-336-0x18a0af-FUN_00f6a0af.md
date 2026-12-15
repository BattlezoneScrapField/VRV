# FUN_00f6a0af (0x18a0af)

- Ticket: T-336
- RVA: `0x18a0af` / VA: `0xf6a0af`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 117 bytes, decoded 117 bytes, 27 instructions
- Body SHA256: `d2be4b6f1d6c73eba0f9390082d763afc0f44e069d9ac914426ae17dfeb156ea`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x18a0af.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18a0af.txt`

<!-- procedure-contracts: 0x18a0af -->

## Observed static contract
- Direct callees observed: 0x18a07a (FUN_00f6a07a), 0xabb1 (FUN_00deabb1)
- Direct callers observed (3 total): 0x189831 (FUN_00f697e2), 0x18a4b4 (FUN_00f6a323), 0x18aa34 (FUN_00f6a773)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, movss:6, shr:2, and:2, call:2, pop:2, push:1, cmp:1, je:1, jmp:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 0
- Image immediates referenced: 0xf6a122, 0xf6a07a, 0xdeabb1, 0x1033828

## Supported behavioral claims
This body a 27-instruction body over 117 retained bytes with 3 observed direct callers. Mnemonic profile: mov:8, movss:6, shr:2, and:2, call:2, pop:2, push:1, cmp:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x18a07a (FUN_00f6a07a), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0x189831 (FUN_00f697e2), 0x18a4b4 (FUN_00f6a323), 0x18aa34 (FUN_00f6a773). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x18a0af; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00f6a0af push esi
00f6a0b0 mov esi ecx
00f6a0b2 mov eax dword ptr [esi + 0x46c]
00f6a0b8 shr eax 0xa
00f6a0bb and eax 0xf
00f6a0be cmp dword ptr [esi + 0x99c] eax
00f6a0c4 je 0xf6a122
00f6a0c6 call 0xf6a07a
00f6a0cb mov eax dword ptr [esi + 0x46c]
00f6a0d1 mov ecx esi
00f6a0d3 shr eax 0xa
00f6a0d6 and eax 0xf
00f6a0d9 mov dword ptr [esi + 0x99c] eax
00f6a0df call 0xdeabb1
00f6a0e4 mov ecx dword ptr [esi + 0x99c]
00f6a0ea mov dl 1
00f6a0ec movss xmm0 dword ptr [eax + 0x30]
00f6a0f1 movss xmm1 dword ptr [eax + 0x38]
00f6a0f6 mov eax dword ptr [esi + 0x478]
00f6a0fc movss dword ptr [esi + 0x9a0] xmm0
00f6a104 movss dword ptr [esi + 0x9a4] xmm1
00f6a10c movss xmm2 dword ptr [eax + 0x2e74]
00f6a114 movss dword ptr [esi + 0x9a8] xmm2
00f6a11c pop esi
00f6a11d jmp 0x1033828
00f6a122 pop esi
00f6a123 ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
