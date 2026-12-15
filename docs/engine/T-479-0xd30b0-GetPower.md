# GetPower (0xd30b0)

- Ticket: T-479
- RVA: `0xd30b0` / VA: `0xeb30b0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 16 instructions
- Body SHA256: `ad0b0f4ce6fef9cbd601146339ea91323249c5aa84ffa4fa03aab2887865cf31`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-479-0xd30b0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd30b0.txt`

<!-- procedure-contracts: 0xd30b0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 2, "jumps_direct": 1, "returns": 2}`
- Mnemonic profile: mov:4, xor:2, pop:2, ret:2, push:1, cmp:1, ja:1, jmp:1, test:1, je:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb30c4, 0xeb30c6, 0xeb30cf

## Supported behavioral claims
A 16-instruction body over 35 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, xor:2, pop:2, ret:2, push:1, cmp:1, ja:1, jmp:1, test:1, je:1. Branch census: {"jumps_conditional": 2, "jumps_direct": 1, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd30b0; no runtime behavior is claimed.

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
00eb30b0 push ebp
00eb30b1 mov ebp esp
00eb30b3 mov eax dword ptr [ebp + 8]
00eb30b6 cmp eax 0xf
00eb30b9 ja 0xeb30c4
00eb30bb mov eax dword ptr [eax*4 + 0x126d940]
00eb30c2 jmp 0xeb30c6
00eb30c4 xor eax eax
00eb30c6 test eax eax
00eb30c8 je 0xeb30cf
00eb30ca mov eax dword ptr [eax + 8]
00eb30cd pop ebp
00eb30ce ret
00eb30cf xor eax eax
00eb30d1 pop ebp
00eb30d2 ret
```

## Acceptance
The per-RVA result in [acceptance-t479.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t479.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-479` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
