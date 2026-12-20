# IsAround (0xd8a11)

- Ticket: T-605
- RVA: `0xd8a11` / VA: `0xeb8a11`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 18 bytes, decoded 18 bytes, 8 instructions
- Body SHA256: `dfcd1bdf615e4c3a1cf4f9110944efe5bafe539cc7792ef8c22936234e57fc6f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd8a11.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd8a11.txt`

<!-- procedure-contracts: 0xd8a11 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:2, push:1, call:1, test:1, setne:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d

## Supported behavioral claims
A 8-instruction body over 18 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, push:1, call:1, test:1, setne:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd8a11; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 8 instructions)
```asm
00eb8a11 push ebp
00eb8a12 mov ebp esp
00eb8a14 mov ecx dword ptr [ebp + 8]
00eb8a17 call 0xdeb37d
00eb8a1c test eax eax
00eb8a1e setne al
00eb8a21 pop ebp
00eb8a22 ret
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
