# FUN_00eb5ba4 (0xd5ba4)

- Ticket: T-331
- RVA: `0xd5ba4` / VA: `0xeb5ba4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 20 bytes, decoded 20 bytes, 7 instructions
- Body SHA256: `cc4f103295832c9286cb0a9ffe02ac175b276e7a7d12886253d601834a10fd75`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xd5ba4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5ba4.txt`

<!-- procedure-contracts: 0xd5ba4 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (3 total): 0xd4ed7 (NoteGameoverByLastWithBase), 0xd4eea (NoteGameoverByScore), 0xd4efd (NoteGameoverByKillLimit)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: ret:2, call:1, test:1, je:1, mov:1, or:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf36c88, 0xeb5bb4

## Supported behavioral claims
This body a 7-instruction body over 20 retained bytes with 3 observed direct callers. Mnemonic profile: ret:2, call:1, test:1, je:1, mov:1, or:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): 0xd4ed7 (NoteGameoverByLastWithBase), 0xd4eea (NoteGameoverByScore), 0xd4efd (NoteGameoverByKillLimit). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5ba4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 7 instructions)
```asm
00eb5ba4 call 0xf36c88
00eb5ba9 test eax eax
00eb5bab je 0xeb5bb4
00eb5bad mov eax dword ptr [eax + 0x420]
00eb5bb3 ret
00eb5bb4 or eax 0xffffffff
00eb5bb7 ret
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
