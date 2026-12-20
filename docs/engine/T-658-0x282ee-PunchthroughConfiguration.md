# PunchthroughConfiguration (0x282ee)

- Ticket: T-658
- RVA: `0x282ee` / VA: `0xe082ee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 19 instructions
- Body SHA256: `70c12bdc96bbbaaf8c4b553e81664f90db5d4a9a10068a4f4653738cca0fa853`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-658-0x282ee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x282ee.txt`

<!-- procedure-contracts: 0x282ee -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x294b06 (FUN_01074ab7)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:15, push:1, pop:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
A 19-instruction body over 75 retained bytes with 1 observed direct caller. Mnemonic profile: mov:15, push:1, pop:1, xor:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x294b06 (FUN_01074ab7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x282ee; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00e082ee push 2
00e082f0 pop eax
00e082f1 mov dword ptr [ecx + 0x10] eax
00e082f4 xor edx edx
00e082f6 mov dword ptr [ecx + 0x1c] eax
00e082f9 mov eax 0xc8
00e082fe mov dword ptr [ecx + 0x24] eax
00e08301 mov dword ptr [ecx + 0x28] eax
00e08304 mov eax ecx
00e08306 mov dword ptr [ecx] 0xf
00e0830c mov dword ptr [ecx + 4] edx
00e0830f mov dword ptr [ecx + 8] 0x32
00e08316 mov dword ptr [ecx + 0xc] edx
00e08319 mov dword ptr [ecx + 0x14] 8
00e08320 mov dword ptr [ecx + 0x18] 0x1e
00e08327 mov dword ptr [ecx + 0x2c] 5
00e0832e mov dword ptr [ecx + 0x20] 0x64
00e08335 mov byte ptr [ecx + 0x30] dl
00e08338 ret
```

## Acceptance
The per-RVA result in [acceptance-t658.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t658.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-658` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
