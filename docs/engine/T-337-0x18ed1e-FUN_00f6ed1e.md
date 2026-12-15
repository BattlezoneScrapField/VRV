# FUN_00f6ed1e (0x18ed1e)

- Ticket: T-337
- RVA: `0x18ed1e` / VA: `0xf6ed1e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 15 instructions
- Body SHA256: `4692ec7534d055f0476a5824c8c70fedb20ac9e8ea8e3f72c195a48ae5eda57b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x18ed1e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18ed1e.txt`

<!-- procedure-contracts: 0x18ed1e -->

## Observed static contract
- Direct callees observed: 0x2b70c0 (FUN_010970c0), 0x2b7100 (FUN_01097100), 0x2b7130 (FUN_01097130)
- Direct callers observed (3 total): 0x18ec94 (FUN_00f6ec68), 0x18eca3 (FUN_00f6ec68), 0x18ecb2 (FUN_00f6ec68)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:3, call:3, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf6ed3f, 0x10970c0, 0x1097100, 0x1097130

## Supported behavioral claims
This body a 15-instruction body over 34 retained bytes with 3 observed direct callers. Mnemonic profile: push:6, mov:3, call:3, test:1, je:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x2b70c0 (FUN_010970c0), 0x2b7100 (FUN_01097100), 0x2b7130 (FUN_01097130). Direct callers (sample): 0x18ec94 (FUN_00f6ec68), 0x18eca3 (FUN_00f6ec68), 0x18ecb2 (FUN_00f6ec68). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x18ed1e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00f6ed1e mov eax ecx
00f6ed20 test eax eax
00f6ed22 je 0xf6ed3f
00f6ed24 push 1
00f6ed26 push ecx
00f6ed27 call 0x10970c0
00f6ed2c push ecx
00f6ed2d push ecx
00f6ed2e mov ecx eax
00f6ed30 call 0x1097100
00f6ed35 push ecx
00f6ed36 push 0
00f6ed38 mov ecx eax
00f6ed3a call 0x1097130
00f6ed3f ret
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
