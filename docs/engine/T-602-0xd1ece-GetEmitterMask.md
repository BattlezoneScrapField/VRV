# GetEmitterMask (0xd1ece)

- Ticket: T-602
- RVA: `0xd1ece` / VA: `0xeb1ece`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 25 bytes, decoded 25 bytes, 11 instructions
- Body SHA256: `1dbf6fad1c5babed585b82f50ece967f10814eef0304cd039d6ea2c578af6e27`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd1ece.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd1ece.txt`

<!-- procedure-contracts: 0xd1ece -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:3, pop:2, ret:2, push:1, call:1, test:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb1edf

## Supported behavioral claims
A 11-instruction body over 25 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, pop:2, ret:2, push:1, call:1, test:1, jne:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd1ece; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00eb1ece push ebp
00eb1ecf mov ebp esp
00eb1ed1 mov ecx dword ptr [ebp + 8]
00eb1ed4 call 0xdeb37d
00eb1ed9 test eax eax
00eb1edb jne 0xeb1edf
00eb1edd pop ebp
00eb1ede ret
00eb1edf mov eax dword ptr [eax + 0x4b0]
00eb1ee5 pop ebp
00eb1ee6 ret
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
