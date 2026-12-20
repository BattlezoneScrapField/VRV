# GetHealth (0xd6b30)

- Ticket: T-605
- RVA: `0xd6b30` / VA: `0xeb6b30`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 12 instructions
- Body SHA256: `7f5a7cb78635887e8b9c87d54f71507b8040da7713b827213f8746203f374553`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6b30.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6b30.txt`

<!-- procedure-contracts: 0xd6b30 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:2, pop:2, ret:2, push:1, call:1, test:1, jne:1, fldz:1, fld:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb6b43

## Supported behavioral claims
A 12-instruction body over 27 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, pop:2, ret:2, push:1, call:1, test:1, jne:1, fldz:1, fld:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6b30; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00eb6b30 push ebp
00eb6b31 mov ebp esp
00eb6b33 mov ecx dword ptr [ebp + 8]
00eb6b36 call 0xdeb37d
00eb6b3b test eax eax
00eb6b3d jne 0xeb6b43
00eb6b3f fldz
00eb6b41 pop ebp
00eb6b42 ret
00eb6b43 fld dword ptr [eax + 0x55c]
00eb6b49 pop ebp
00eb6b4a ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
