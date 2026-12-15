# FUN_00f58cba (0x178cba)

- Ticket: T-338
- RVA: `0x178cba` / VA: `0xf58cba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 49 bytes, decoded 49 bytes, 17 instructions
- Body SHA256: `fee6db7b7792480706735088a70c3ab81e781e6eb63b750a2f12b0121f3e658b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x178cba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x178cba.txt`

<!-- procedure-contracts: 0x178cba -->

## Observed static contract
- Direct callees observed: 0xa4fe7 (FUN_00e84fe7)
- Direct callers observed (1 total): 0x178bed (FUN_00f58ac4)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:3, mov:3, lea:1, call:1, test:1, je:1, movss:1, comiss:1, ja:1, xor:1, pop:1, leave:1
- SSE/FPU mnemonics: comiss, movss
- Stack memory operands: 3
- Image immediates referenced: 0xe84fe7, 0xf58ce6, 0xf58ce8

## Supported behavioral claims
This body a 17-instruction body over 49 retained bytes with 1 observed direct callers. Mnemonic profile: push:3, mov:3, lea:1, call:1, test:1, je:1, movss:1, comiss:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xa4fe7 (FUN_00e84fe7). Direct callers (sample): 0x178bed (FUN_00f58ac4). SSE/FPU mnemonics: comiss, movss. These are static observations from the retained linear decode of 0x178cba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00f58cba push ebp
00f58cbb mov ebp esp
00f58cbd push ecx
00f58cbe push esi
00f58cbf mov esi dword ptr [ecx + 0x478]
00f58cc5 lea edx [ebp - 4]
00f58cc8 mov dword ptr [ebp - 4] 0x7f7fffff
00f58ccf call 0xe84fe7
00f58cd4 test eax eax
00f58cd6 je 0xf58ce6
00f58cd8 movss xmm0 dword ptr [esi + 0x396c]
00f58ce0 comiss xmm0 dword ptr [ebp - 4]
00f58ce4 ja 0xf58ce8
00f58ce6 xor eax eax
00f58ce8 pop esi
00f58ce9 leave
00f58cea ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
