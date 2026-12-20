# StartEarthQuake (0xd6160)

- Ticket: T-605
- RVA: `0xd6160` / VA: `0xeb6160`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 14 bytes, decoded 14 bytes, 5 instructions
- Body SHA256: `082493edcaff5063d06b3c7131bb09e27f00eb0fa86558a3b20f68b1da951f56`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6160.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6160.txt`

<!-- procedure-contracts: 0xd6160 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_direct": 1}`
- Mnemonic profile: push:1, mov:1, movss:1, pop:1, jmp:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 1
- Image immediates referenced: 0x100628c

## Supported behavioral claims
A 5-instruction body over 14 retained bytes with 0 observed direct callers. Mnemonic profile: push:1, mov:1, movss:1, pop:1, jmp:1. Branch census: {"jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd6160; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 5 instructions)
```asm
00eb6160 push ebp
00eb6161 mov ebp esp
00eb6163 movss xmm0 dword ptr [ebp + 8]
00eb6168 pop ebp
00eb6169 jmp 0x100628c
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
