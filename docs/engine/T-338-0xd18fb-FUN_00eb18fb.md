# FUN_00eb18fb (0xd18fb)

- Ticket: T-338
- RVA: `0xd18fb` / VA: `0xeb18fb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 32 bytes, decoded 32 bytes, 16 instructions
- Body SHA256: `6b33970352ba9c6c47fb0e96e098fa74e77f159590f7d1f15798d30a84e930d9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xd18fb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd18fb.txt`

<!-- procedure-contracts: 0xd18fb -->

## Observed static contract
- Direct callees observed: 0x182aed (FUN_00f62aed)
- Direct callers observed (1 total): 0xd18a8 (FUN_00eb187f)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:3, mov:2, inc:2, pop:2, xor:1, call:1, test:1, jne:1, cmp:1, jle:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf62aed, 0xeb1918, 0xeb1906

## Supported behavioral claims
This body a 16-instruction body over 32 retained bytes with 1 observed direct callers. Mnemonic profile: push:3, mov:2, inc:2, pop:2, xor:1, call:1, test:1, jne:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x182aed (FUN_00f62aed). Direct callers (sample): 0xd18a8 (FUN_00eb187f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd18fb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00eb18fb push esi
00eb18fc xor esi esi
00eb18fe push edi
00eb18ff mov edi dword ptr [ecx + 0x49c]
00eb1905 inc esi
00eb1906 push esi
00eb1907 mov ecx edi
00eb1909 call 0xf62aed
00eb190e test eax eax
00eb1910 jne 0xeb1918
00eb1912 inc esi
00eb1913 cmp esi 9
00eb1916 jle 0xeb1906
00eb1918 pop edi
00eb1919 pop esi
00eb191a ret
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
