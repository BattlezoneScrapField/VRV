# AddIdleAnim (0xd5766)

- Ticket: T-331
- RVA: `0xd5766` / VA: `0xeb5766`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 42 bytes, decoded 42 bytes, 14 instructions
- Body SHA256: `bf04b18d6001663fc579e683521ed373420ae63ead7608612ae553c96f447c58`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xd5766.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5766.txt`

<!-- procedure-contracts: 0xd5766 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x1640a1 (FUN_00f440a1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:4, push:2, call:2, test:1, je:1, cmp:1, jne:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf36c88, 0xeb578e, 0xeb578e, 0xf440a1

## Supported behavioral claims
This body a 14-instruction body over 42 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:2, call:2, test:1, je:1, cmp:1, jne:1, pop:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x1640a1 (FUN_00f440a1). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5766; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00eb5766 push ebp
00eb5767 mov ebp esp
00eb5769 mov ecx dword ptr [ebp + 8]
00eb576c call 0xf36c88
00eb5771 test eax eax
00eb5773 je 0xeb578e
00eb5775 mov ecx dword ptr [eax + 0x478]
00eb577b cmp dword ptr [ecx + 0x20] 0x414e4d4c
00eb5782 jne 0xeb578e
00eb5784 push dword ptr [ebp + 0xc]
00eb5787 mov ecx eax
00eb5789 call 0xf440a1
00eb578e pop ebp
00eb578f ret
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
