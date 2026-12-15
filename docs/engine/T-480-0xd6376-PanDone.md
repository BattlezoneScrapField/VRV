# PanDone (0xd6376)

- Ticket: T-480
- RVA: `0xd6376` / VA: `0xeb6376`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 9 instructions
- Body SHA256: `c925cc687c7ac028355c1f332fbd0452752bcf90a2793cc04528a1151f210b82`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-480-0xd6376.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6376.txt`

<!-- procedure-contracts: 0xd6376 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: mov:3, cmp:2, jne:2, ret:2
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123d730, 0xeb6395, 0xeb6395

## Supported behavioral claims
A 9-instruction body over 34 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, cmp:2, jne:2, ret:2. Branch census: {"jumps_conditional": 2, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6376; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00eb6376 cmp dword ptr [0x123d730] 0
00eb637d jne 0xeb6395
00eb637f cmp byte ptr [0x188fe1d] 0
00eb6386 jne 0xeb6395
00eb6388 mov al byte ptr [0xb64032e]
00eb638d mov byte ptr [0xb64032e] 0
00eb6394 ret
00eb6395 mov al 1
00eb6397 ret
```

## Acceptance
The per-RVA result in [acceptance-t480.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t480.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-480` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
