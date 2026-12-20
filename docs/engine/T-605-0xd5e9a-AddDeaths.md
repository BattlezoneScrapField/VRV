# AddDeaths (0xd5e9a)

- Ticket: T-605
- RVA: `0xd5e9a` / VA: `0xeb5e9a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 15 bytes, decoded 15 bytes, 6 instructions
- Body SHA256: `24809135bcb0edd109787a4a1654cd972465eefd88e80deb4d27fd4a0f28ed1c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5e9a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5e9a.txt`

<!-- procedure-contracts: 0xd5e9a -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_direct": 1}`
- Mnemonic profile: mov:3, push:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfb5fe9

## Supported behavioral claims
A 6-instruction body over 15 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, push:1, pop:1, jmp:1. Branch census: {"jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5e9a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 6 instructions)
```asm
00eb5e9a push ebp
00eb5e9b mov ebp esp
00eb5e9d mov edx dword ptr [ebp + 0xc]
00eb5ea0 mov ecx dword ptr [ebp + 8]
00eb5ea3 pop ebp
00eb5ea4 jmp 0xfb5fe9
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
