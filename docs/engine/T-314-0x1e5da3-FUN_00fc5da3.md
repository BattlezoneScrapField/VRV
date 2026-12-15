# FUN_00fc5da3 (0x1e5da3)

- Ticket: T-314
- RVA: `0x1e5da3` / VA: `0xfc5da3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 14 instructions
- Body SHA256: `efc335e47c9d44eeeedbf75e48b7a16046e11fe89532373b43284c999b599077`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-314-0x1e5da3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e5da3.txt`

<!-- procedure-contracts: 0x1e5da3 -->

## Observed static contract
- Direct callees observed: 0x1e357f (FUN_00fc357f), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (1 total): 0xfc5fd (FUN_00edc5ee)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:3, pop:3, mov:2, call:2, test:1, je:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfc5dc9, 0xfc357f, 0xe52e8d

## Supported behavioral claims
This body a 14-instruction body over 40 retained bytes with 1 observed direct callers. Mnemonic profile: push:3, pop:3, mov:2, call:2, test:1, je:1, and:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1e357f (FUN_00fc357f), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0xfc5fd (FUN_00edc5ee). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e5da3; no runtime behavior is claimed.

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
00fc5da3 push esi
00fc5da4 mov esi dword ptr [0x12a21a0]
00fc5daa test esi esi
00fc5dac je 0xfc5dc9
00fc5dae mov ecx esi
00fc5db0 call 0xfc357f
00fc5db5 push 0x6e0
00fc5dba push esi
00fc5dbb call 0xe52e8d
00fc5dc0 and dword ptr [0x12a21a0] 0
00fc5dc7 pop ecx
00fc5dc8 pop ecx
00fc5dc9 pop esi
00fc5dca ret
```

## Acceptance
The per-RVA result in [acceptance-t314.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t314.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-314` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
