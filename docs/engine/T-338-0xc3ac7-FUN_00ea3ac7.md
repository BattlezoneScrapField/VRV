# FUN_00ea3ac7 (0xc3ac7)

- Ticket: T-338
- RVA: `0xc3ac7` / VA: `0xea3ac7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 57 bytes, decoded 57 bytes, 19 instructions
- Body SHA256: `dbd474f1e2035660edd78b4c8212501fc8f559d345a96916d61f919ea3b43a6a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xc3ac7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc3ac7.txt`

<!-- procedure-contracts: 0xc3ac7 -->

## Observed static contract
- Direct callees observed: 0xe8d2c (FUN_00ec8d2c), 0x25c296 (FUN_0103c296), 0x25c296 (FUN_0103c296)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:3, call:3, pop:2, and:1, cmp:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xec8d2c, 0xea3afb, 0x103c296, 0x103c296

## Supported behavioral claims
This body a 19-instruction body over 57 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, push:3, call:3, pop:2, and:1, cmp:1, jne:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xe8d2c (FUN_00ec8d2c), 0x25c296 (FUN_0103c296), 0x25c296 (FUN_0103c296). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc3ac7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00ea3ac7 push ebp
00ea3ac8 mov ebp esp
00ea3aca and esp 0xfffffff8
00ea3acd push ecx
00ea3ace push esi
00ea3acf mov esi ecx
00ea3ad1 call 0xec8d2c
00ea3ad6 cmp dword ptr [esi + 0x11c] 7
00ea3add jne 0xea3afb
00ea3adf mov ecx dword ptr [esi + 0x14]
00ea3ae2 mov ecx dword ptr [ecx + 0x73c]
00ea3ae8 call 0x103c296
00ea3aed mov ecx dword ptr [esi + 0x14]
00ea3af0 mov ecx dword ptr [ecx + 0x738]
00ea3af6 call 0x103c296
00ea3afb pop esi
00ea3afc mov esp ebp
00ea3afe pop ebp
00ea3aff ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
