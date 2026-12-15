# AudioMessage (0xef0b7)

- Ticket: T-337
- RVA: `0xef0b7` / VA: `0xecf0b7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 19 bytes, decoded 19 bytes, 9 instructions
- Body SHA256: `07359d6a65deaf1b890790762a839c6ca1e2a2a963f844c7c489a6c5d46da5da`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xef0b7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xef0b7.txt`

<!-- procedure-contracts: 0xef0b7 -->

## Observed static contract
- Direct callees observed: 0xeef02 (FUN_00ecef02)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:2, pop:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xecef02

## Supported behavioral claims
This body a 9-instruction body over 19 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, push:2, pop:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xeef02 (FUN_00ecef02). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xef0b7; no runtime behavior is claimed.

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
00ecf0b7 push ebp
00ecf0b8 mov ebp esp
00ecf0ba mov dl byte ptr [ebp + 0xc]
00ecf0bd mov ecx dword ptr [ebp + 8]
00ecf0c0 push 1
00ecf0c2 call 0xecef02
00ecf0c7 pop ecx
00ecf0c8 pop ebp
00ecf0c9 ret
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
