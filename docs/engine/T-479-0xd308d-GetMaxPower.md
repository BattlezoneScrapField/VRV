# GetMaxPower (0xd308d)

- Ticket: T-479
- RVA: `0xd308d` / VA: `0xeb308d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 16 instructions
- Body SHA256: `d792b394d9db9cb2b8b32b8a2e7d5d2dcd2d261ce05035dce2f933c1bb1591a6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-479-0xd308d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd308d.txt`

<!-- procedure-contracts: 0xd308d -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 2, "jumps_direct": 1, "returns": 2}`
- Mnemonic profile: mov:4, xor:2, pop:2, ret:2, push:1, cmp:1, ja:1, jmp:1, test:1, je:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb30a1, 0xeb30a3, 0xeb30ac

## Supported behavioral claims
A 16-instruction body over 35 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, xor:2, pop:2, ret:2, push:1, cmp:1, ja:1, jmp:1, test:1, je:1. Branch census: {"jumps_conditional": 2, "jumps_direct": 1, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd308d; no runtime behavior is claimed.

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
00eb308d push ebp
00eb308e mov ebp esp
00eb3090 mov eax dword ptr [ebp + 8]
00eb3093 cmp eax 0xf
00eb3096 ja 0xeb30a1
00eb3098 mov eax dword ptr [eax*4 + 0x126d940]
00eb309f jmp 0xeb30a3
00eb30a1 xor eax eax
00eb30a3 test eax eax
00eb30a5 je 0xeb30ac
00eb30a7 mov eax dword ptr [eax + 0xc]
00eb30aa pop ebp
00eb30ab ret
00eb30ac xor eax eax
00eb30ae pop ebp
00eb30af ret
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
