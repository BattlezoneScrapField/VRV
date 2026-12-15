# StopMovie (0xaf301)

- Ticket: T-470
- RVA: `0xaf301` / VA: `0xe8f301`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 14 instructions
- Body SHA256: `bfae1223d962d9bd71fde4e95e5acd915a26e7de7107190c66ffc6c14da8d165`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-470-0xaf301.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xaf301.txt`

<!-- procedure-contracts: 0xaf301 -->

## Observed static contract
- Direct callees observed: 0x7458d (memset)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, xor:1, call:1, and:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe5458d

## Supported behavioral claims
A 14-instruction body over 55 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, xor:1, call:1, and:1, add:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x7458d (memset). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xaf301; no runtime behavior is claimed.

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
00e8f301 push ebx
00e8f302 push 0x40
00e8f304 xor ebx ebx
00e8f306 push ebx
00e8f307 push 0xb643428
00e8f30c call 0xe5458d
00e8f311 and dword ptr [0x186206c] ebx
00e8f317 add esp 0xc
00e8f31a mov byte ptr [0x186004e] bl
00e8f320 mov byte ptr [0x186004d] bl
00e8f326 mov dword ptr [0x18619fc] ebx
00e8f32c mov dword ptr [0x186a60c] 0x3e8
00e8f336 pop ebx
00e8f337 ret
```

## Acceptance
The per-RVA result in [acceptance-t470.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t470.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-470` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
