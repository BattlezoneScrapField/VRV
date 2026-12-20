# GetUserTarget (0xd85dc)

- Ticket: T-605
- RVA: `0xd85dc` / VA: `0xeb85dc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 11 instructions
- Body SHA256: `ebefe06feb1e09cc0b532ff1c25e482fd060bb49d17f27f7e55890cdc55e4ade`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd85dc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd85dc.txt`

<!-- procedure-contracts: 0xd85dc -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: mov:3, test:2, je:2, ret:2, call:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xeb85fc, 0xf36c88, 0xeb85fc

## Supported behavioral claims
A 11-instruction body over 35 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, test:2, je:2, ret:2, call:1, xor:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd85dc; no runtime behavior is claimed.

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
00eb85dc mov ecx dword ptr [0x126d8c8]
00eb85e2 test ecx ecx
00eb85e4 je 0xeb85fc
00eb85e6 mov ecx dword ptr [ecx + 0x570]
00eb85ec call 0xf36c88
00eb85f1 test eax eax
00eb85f3 je 0xeb85fc
00eb85f5 mov eax dword ptr [eax + 0x2e0]
00eb85fb ret
00eb85fc xor eax eax
00eb85fe ret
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
