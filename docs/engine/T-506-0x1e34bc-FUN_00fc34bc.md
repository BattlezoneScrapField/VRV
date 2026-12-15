# FUN_00fc34bc (0x1e34bc)

- Ticket: T-506
- RVA: `0x1e34bc` / VA: `0xfc34bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 178 bytes, decoded 178 bytes, 65 instructions
- Body SHA256: `2887689533b7d590b1ab76e3e2599141af1ecb5fbcb43b65c9e9efeb23c84d18`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-506-0x1e34bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e34bc.txt`

<!-- procedure-contracts: 0x1e34bc -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x1e3355 (FUN_00fc32e6)
- Branch census: `{"jumps_conditional": 17, "returns": 16}`
- Mnemonic profile: mov:16, ret:16, je:13, sub:13, cmp:2, ja:2, jne:2, movzx:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfc353c, 0xfc3536, 0xfc350a, 0xfc3504, 0xfc34fe, 0xfc34f8, 0xfc34f2, 0xfc34ec

## Supported behavioral claims
A 65-instruction body over 178 retained bytes with 1 observed direct caller. Mnemonic profile: mov:16, ret:16, je:13, sub:13, cmp:2, ja:2, jne:2, movzx:1. Branch census: {"jumps_conditional": 17, "returns": 16}. Resolved callees (sample): none. Direct callers (sample): 0x1e3355 (FUN_00fc32e6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e34bc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 65 instructions)
```asm
00fc34bc movzx eax cl
00fc34bf cmp eax 0x3e
00fc34c2 ja 0xfc353c
00fc34c4 je 0xfc3536
00fc34c6 cmp eax 0x14
00fc34c9 ja 0xfc350a
00fc34cb je 0xfc3504
00fc34cd sub eax 0xa
00fc34d0 je 0xfc34fe
00fc34d2 sub eax 1
00fc34d5 je 0xfc34f8
00fc34d7 sub eax 1
00fc34da je 0xfc34f2
00fc34dc sub eax 5
00fc34df je 0xfc34ec
00fc34e1 sub eax 1
00fc34e4 jne 0xfc3550
00fc34e6 mov eax 0x11b3194
00fc34eb ret
00fc34ec mov eax 0x11b3114
00fc34f1 ret
00fc34f2 mov eax 0x11b317c
00fc34f7 ret
00fc34f8 mov eax 0x11b315c
00fc34fd ret
00fc34fe mov eax 0x11b3134
00fc3503 ret
00fc3504 mov eax 0x11b31ac
00fc3509 ret
00fc350a sub eax 0x17
00fc350d je 0xfc3530
00fc350f sub eax 1
```

## Acceptance
The per-RVA result in [acceptance-t506.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t506.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-506` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
