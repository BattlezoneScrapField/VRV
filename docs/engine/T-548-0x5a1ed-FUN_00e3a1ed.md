# FUN_00e3a1ed (0x5a1ed)

- Ticket: T-548
- RVA: `0x5a1ed` / VA: `0xe3a1ed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 41 bytes, decoded 41 bytes, 18 instructions
- Body SHA256: `ea79fb6136b12554044d1396e55e4fa47beb5af576c40d2bb01306afe577b010`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-548-0x5a1ed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5a1ed.txt`

<!-- procedure-contracts: 0x5a1ed -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0x5a0f8 (FUN_00e3a0ee), 0x326622 (FUN_01106607), 0x3269a5 (FUN_01106993), 0x326a4a (FUN_01106a3e)
- Branch census: `{"jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:6, test:2, jne:2, jmp:2, push:1, jae:1, je:1, cmp:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe3a20b, 0xe3a212, 0xe3a202, 0xe3a205, 0xe3a212, 0xe3a1fb

## Supported behavioral claims
A 18-instruction body over 41 retained bytes with 4 observed direct callers. Mnemonic profile: mov:6, test:2, jne:2, jmp:2, push:1, jae:1, je:1, cmp:1, pop:1, ret:1. Branch census: {"jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x5a0f8 (FUN_00e3a0ee), 0x326622 (FUN_01106607), 0x3269a5 (FUN_01106993), 0x326a4a (FUN_01106a3e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5a1ed; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00e3a1ed push ebp
00e3a1ee mov ebp esp
00e3a1f0 mov eax dword ptr [0xb642000]
00e3a1f5 test eax eax
00e3a1f7 jne 0xe3a20b
00e3a1f9 jmp 0xe3a212
00e3a1fb jae 0xe3a202
00e3a1fd mov ecx dword ptr [eax + 8]
00e3a200 jmp 0xe3a205
00e3a202 mov ecx dword ptr [eax + 0xc]
00e3a205 test ecx ecx
00e3a207 je 0xe3a212
00e3a209 mov eax ecx
00e3a20b mov ecx dword ptr [eax]
00e3a20d cmp dword ptr [ebp + 8] ecx
00e3a210 jne 0xe3a1fb
00e3a212 pop ebp
00e3a213 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t548.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t548.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-548` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
