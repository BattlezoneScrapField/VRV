# FUN_00deca48 (0xca48)

- Ticket: T-335
- RVA: `0xca48` / VA: `0xdeca48`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 39 bytes, decoded 39 bytes, 16 instructions
- Body SHA256: `955ad779d8bd826e38d840218d53c9b04e0436f2f3cf91cf7546711e93c11966`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xca48.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xca48.txt`

<!-- procedure-contracts: 0xca48 -->

## Observed static contract
- Direct callees observed: 0xca1e (FUN_00deca1e)
- Direct callers observed (46 total): 0xa63a4 (FUN_00e8637d), 0xab489 (FUN_00e8b417), 0xb5958 (FUN_00e9591c), 0xba1ce (FUN_00e99ddd), 0xc146f (FUN_00ea1447), 0xc458c (FUN_00ea4547), 0xc4e57 (FUN_00ea4d59), 0xcb298 (FUN_00eab253)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:2, test:2, je:2, and:1, call:1, jmp:1, xor:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeca69, 0xdeca1e, 0xdeca69, 0xdeca6b

## Supported behavioral claims
This body a 16-instruction body over 39 retained bytes with 46 observed direct callers. Mnemonic profile: mov:4, push:2, test:2, je:2, and:1, call:1, jmp:1, xor:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xca1e (FUN_00deca1e). Direct callers (sample): 0xa63a4 (FUN_00e8637d), 0xab489 (FUN_00e8b417), 0xb5958 (FUN_00e9591c), 0xba1ce (FUN_00e99ddd), 0xc146f (FUN_00ea1447), 0xc458c (FUN_00ea4547). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xca48; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00deca48 push ebp
00deca49 mov ebp esp
00deca4b mov eax dword ptr [ebp + 8]
00deca4e test eax eax
00deca50 je 0xdeca69
00deca52 mov eax dword ptr [eax + 0x2e8]
00deca58 and eax 0xf
00deca5b push eax
00deca5c call 0xdeca1e
00deca61 test al al
00deca63 je 0xdeca69
00deca65 mov al 1
00deca67 jmp 0xdeca6b
00deca69 xor al al
00deca6b pop ebp
00deca6c ret 4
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
