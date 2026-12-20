# IsPowerup (0xd24a4)

- Ticket: T-602
- RVA: `0xd24a4` / VA: `0xeb24a4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 30 bytes, decoded 30 bytes, 13 instructions
- Body SHA256: `ccec689adf5e714df5d65f1f676d580279e95139d2d3d923af78afd5a9d9f342`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd24a4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd24a4.txt`

<!-- procedure-contracts: 0xd24a4 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:4, pop:2, push:1, call:1, test:1, jne:1, xor:1, ret:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb24b9

## Supported behavioral claims
A 13-instruction body over 30 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, pop:2, push:1, call:1, test:1, jne:1, xor:1, ret:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd24a4; no runtime behavior is claimed.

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
00eb24a4 push ebp
00eb24a5 mov ebp esp
00eb24a7 mov ecx dword ptr [ebp + 8]
00eb24aa call 0xdeb37d
00eb24af mov ecx eax
00eb24b1 test ecx ecx
00eb24b3 jne 0xeb24b9
00eb24b5 xor al al
00eb24b7 pop ebp
00eb24b8 ret
00eb24b9 mov eax dword ptr [ecx]
00eb24bb pop ebp
00eb24bc jmp dword ptr [eax + 0xd8]
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
