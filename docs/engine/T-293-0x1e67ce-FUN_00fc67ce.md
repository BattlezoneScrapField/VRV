# FUN_00fc67ce (0x1e67ce)

- Ticket: T-293
- RVA: `0x1e67ce` / VA: `0xfc67ce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 30 bytes, decoded 30 bytes, 13 instructions
- Body SHA256: `1ede3d7bb91b89a81d7fc0320ef9ccf59b1b7bd4ec1b414a6efd2226a2229603`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-293-0x1e67ce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e67ce.txt`

<!-- procedure-contracts: 0x1e67ce -->

## Observed static contract
- Direct callees observed: 0x1e8699 (FUN_00fc8699), 0x1e8699 (FUN_00fc8699)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:4, push:2, call:2, pop:2, cmp:1, setg:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfc8699, 0xfc8699

## Supported behavioral claims
This body a 13-instruction body over 30 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:2, call:2, pop:2, cmp:1, setg:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x1e8699 (FUN_00fc8699), 0x1e8699 (FUN_00fc8699). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e67ce; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00fc67ce push ebp
00fc67cf mov ebp esp
00fc67d1 mov ecx dword ptr [ebp + 8]
00fc67d4 push esi
00fc67d5 call 0xfc8699
00fc67da mov ecx dword ptr [ebp + 0xc]
00fc67dd mov esi eax
00fc67df call 0xfc8699
00fc67e4 cmp eax esi
00fc67e6 pop esi
00fc67e7 setg al
00fc67ea pop ebp
00fc67eb ret
```

## Acceptance
The per-RVA result in [acceptance-t293.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t293.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-293` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
