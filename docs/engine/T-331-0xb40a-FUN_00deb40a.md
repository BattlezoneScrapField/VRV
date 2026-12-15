# FUN_00deb40a (0xb40a)

- Ticket: T-331
- RVA: `0xb40a` / VA: `0xdeb40a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 16 instructions
- Body SHA256: `e34209817a6381d9767d5d2233a29f2a6cf43d091edd39c64623c579ba2108db`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xb40a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb40a.txt`

<!-- procedure-contracts: 0xb40a -->

## Observed static contract
- Direct callees observed: 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, test:1, je:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1185dd4, 0xdeb426, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 35 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, test:1, je:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xb40a; no runtime behavior is claimed.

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
00deb40a push ebp
00deb40b mov ebp esp
00deb40d test byte ptr [ebp + 8] 1
00deb411 push esi
00deb412 mov esi ecx
00deb414 mov dword ptr [esi] 0x1185dd4
00deb41a je 0xdeb426
00deb41c push 8
00deb41e push esi
00deb41f call 0xe52e8d
00deb424 pop ecx
00deb425 pop ecx
00deb426 mov eax esi
00deb428 pop esi
00deb429 pop ebp
00deb42a ret 4
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
