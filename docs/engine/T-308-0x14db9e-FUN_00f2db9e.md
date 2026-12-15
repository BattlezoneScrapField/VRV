# FUN_00f2db9e (0x14db9e)

- Ticket: T-308
- RVA: `0x14db9e` / VA: `0xf2db9e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 49 bytes, decoded 49 bytes, 26 instructions
- Body SHA256: `5ecf9f68f109c39cf990c5d5982d60b01981c53dab9610dae15dbb7e2496a1dd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-308-0x14db9e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14db9e.txt`

<!-- procedure-contracts: 0x14db9e -->

## Observed static contract
- Direct callees observed: 0x14b77e (FUN_00f2b77e)
- Direct callers observed (2 total): 0xae37e (FUN_00e8e278), 0xae3ce (FUN_00e8e278)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:4, pop:4, cdq:2, idiv:2, cmp:2, ja:2, call:1, jmp:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf2dbc7, 0xf2dbc7, 0xf2b77e, 0xf2dbc9

## Supported behavioral claims
This body a 26-instruction body over 49 retained bytes with 2 observed direct callers. Mnemonic profile: push:6, mov:4, pop:4, cdq:2, idiv:2, cmp:2, ja:2, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x14b77e (FUN_00f2b77e). Direct callers (sample): 0xae37e (FUN_00e8e278), 0xae3ce (FUN_00e8e278). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14db9e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00f2db9e push ebp
00f2db9f mov ebp esp
00f2dba1 mov eax dword ptr [ebp + 8]
00f2dba4 push esi
00f2dba5 push edi
00f2dba6 cdq
00f2dba7 push 0xa
00f2dba9 pop edi
00f2dbaa idiv edi
00f2dbac mov esi eax
00f2dbae mov eax dword ptr [ebp + 8]
00f2dbb1 cdq
00f2dbb2 idiv edi
00f2dbb4 cmp esi 9
00f2dbb7 ja 0xf2dbc7
00f2dbb9 cmp edx 9
00f2dbbc ja 0xf2dbc7
00f2dbbe push edx
00f2dbbf push esi
00f2dbc0 call 0xf2b77e
00f2dbc5 jmp 0xf2dbc9
00f2dbc7 xor eax eax
00f2dbc9 pop edi
00f2dbca pop esi
00f2dbcb pop ebp
00f2dbcc ret 4
```

## Acceptance
The per-RVA result in [acceptance-t308.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t308.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-308` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
