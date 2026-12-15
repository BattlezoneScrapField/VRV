# IsFlying2 (0xd440f)

- Ticket: T-338
- RVA: `0xd440f` / VA: `0xeb440f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 36 bytes, decoded 36 bytes, 16 instructions
- Body SHA256: `01d8c4c161a49a14094edce0d2a126334975e7f8cfa0579b16cf670a28a16f11`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xd440f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd440f.txt`

<!-- procedure-contracts: 0xd440f -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: mov:3, test:2, je:2, pop:2, ret:2, push:1, call:1, shr:1, and:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb442f, 0xdeb37d, 0xeb442f

## Supported behavioral claims
This body a 16-instruction body over 36 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, test:2, je:2, pop:2, ret:2, push:1, call:1, shr:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd440f; no runtime behavior is claimed.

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
00eb440f push ebp
00eb4410 mov ebp esp
00eb4412 mov ecx dword ptr [ebp + 8]
00eb4415 test ecx ecx
00eb4417 je 0xeb442f
00eb4419 call 0xdeb37d
00eb441e test eax eax
00eb4420 je 0xeb442f
00eb4422 mov eax dword ptr [eax + 0x2e8]
00eb4428 shr eax 0x11
00eb442b and al 1
00eb442d pop ebp
00eb442e ret
00eb442f xor al al
00eb4431 pop ebp
00eb4432 ret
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
