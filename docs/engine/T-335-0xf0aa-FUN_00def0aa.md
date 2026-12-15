# FUN_00def0aa (0xf0aa)

- Ticket: T-335
- RVA: `0xf0aa` / VA: `0xdef0aa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 32 bytes, decoded 32 bytes, 17 instructions
- Body SHA256: `d58090490a2b628f84c26acfc41665809c500f82ad76caa23df419758147efff`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xf0aa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf0aa.txt`

<!-- procedure-contracts: 0xf0aa -->

## Observed static contract
- Direct callees observed: 0xf086 (FUN_00def086)
- Direct callers observed (1 total): 0xef73 (FUN_00deef61)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, movsd:4, pop:3, mov:2, call:1, lea:1, ret:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 3
- Image immediates referenced: 0xdef086

## Supported behavioral claims
This body a 17-instruction body over 32 retained bytes with 1 observed direct callers. Mnemonic profile: push:5, movsd:4, pop:3, mov:2, call:1, lea:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xf086 (FUN_00def086). Direct callers (sample): 0xef73 (FUN_00deef61). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0xf0aa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00def0aa push ebp
00def0ab mov ebp esp
00def0ad push esi
00def0ae push edi
00def0af push dword ptr [ebp + 0xc]
00def0b2 push dword ptr [ebp + 8]
00def0b5 call 0xdef086
00def0ba mov esi dword ptr [ebp + 0x10]
00def0bd lea edi [eax + 8]
00def0c0 movsd dword ptr es:[edi] dword ptr [esi]
00def0c1 movsd dword ptr es:[edi] dword ptr [esi]
00def0c2 movsd dword ptr es:[edi] dword ptr [esi]
00def0c3 movsd dword ptr es:[edi] dword ptr [esi]
00def0c4 pop edi
00def0c5 pop esi
00def0c6 pop ebp
00def0c7 ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
