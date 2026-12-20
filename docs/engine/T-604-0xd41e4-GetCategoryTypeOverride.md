# GetCategoryTypeOverride (0xd41e4)

- Ticket: T-604
- RVA: `0xd41e4` / VA: `0xeb41e4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 14 instructions
- Body SHA256: `8297a113aaa92ff7820facee990a5c3a58cac85099a7c60b946ecfd63fdb813f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd41e4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd41e4.txt`

<!-- procedure-contracts: 0xd41e4 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:4, pop:3, push:2, ret:2, call:1, test:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb41f8

## Supported behavioral claims
A 14-instruction body over 34 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, pop:3, push:2, ret:2, call:1, test:1, jne:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd41e4; no runtime behavior is claimed.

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
00eb41e4 push ebp
00eb41e5 mov ebp esp
00eb41e7 mov ecx dword ptr [ebp + 8]
00eb41ea call 0xdeb37d
00eb41ef test eax eax
00eb41f1 jne 0xeb41f8
00eb41f3 push -2
00eb41f5 pop eax
00eb41f6 pop ebp
00eb41f7 ret
00eb41f8 mov eax dword ptr [eax + 0x478]
00eb41fe mov eax dword ptr [eax + 0x17cc]
00eb4204 pop ebp
00eb4205 ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
