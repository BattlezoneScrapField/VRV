# IsPowered (0xd1f5e)

- Ticket: T-602
- RVA: `0xd1f5e` / VA: `0xeb1f5e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 32 bytes, decoded 32 bytes, 14 instructions
- Body SHA256: `3128f062c0319efb6d30d41f0625a3e5ae25f63eaa8bd037bf005bb5f89751fb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd1f5e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd1f5e.txt`

<!-- procedure-contracts: 0xd1f5e -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:3, pop:2, ret:2, push:1, call:1, test:1, jne:1, xor:1, shr:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb1f71

## Supported behavioral claims
A 14-instruction body over 32 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, pop:2, ret:2, push:1, call:1, test:1, jne:1, xor:1, shr:1, and:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd1f5e; no runtime behavior is claimed.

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
00eb1f5e push ebp
00eb1f5f mov ebp esp
00eb1f61 mov ecx dword ptr [ebp + 8]
00eb1f64 call 0xdeb37d
00eb1f69 test eax eax
00eb1f6b jne 0xeb1f71
00eb1f6d xor al al
00eb1f6f pop ebp
00eb1f70 ret
00eb1f71 mov eax dword ptr [eax + 0x2e8]
00eb1f77 shr eax 0xc
00eb1f7a and al 1
00eb1f7c pop ebp
00eb1f7d ret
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
