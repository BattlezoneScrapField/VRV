# FUN_00ec0c2a (0xe0c2a)

- Ticket: T-308
- RVA: `0xe0c2a` / VA: `0xec0c2a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 22 instructions
- Body SHA256: `711024e11d27b4b71edd07dc6a3417d53dbacddf2659c6dcc2938c9190e06135`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-308-0xe0c2a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe0c2a.txt`

<!-- procedure-contracts: 0xe0c2a -->

## Observed static contract
- Direct callees observed: 0xa16aa (FUN_00e816aa)
- Direct callers observed (20 total): 0xa7f96 (FUN_00e87f96), 0xa8dd9 (FUN_00e88dd9), 0xac98f (FUN_00e8c98e), 0xae264 (FUN_00e8e23b), 0xb80d3 (FUN_00e980d3), 0xbd8b5 (FUN_00e9d8b5), 0xbf938 (FUN_00e9f938), 0xbfec2 (FUN_00e9fec2)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:19, call:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe816aa, 0x118ef10

## Supported behavioral claims
This body a 22-instruction body over 79 retained bytes with 20 observed direct callers. Mnemonic profile: mov:19, call:1, xor:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xa16aa (FUN_00e816aa). Direct callers (sample): 0xa7f96 (FUN_00e87f96), 0xa8dd9 (FUN_00e88dd9), 0xac98f (FUN_00e8c98e), 0xae264 (FUN_00e8e23b), 0xb80d3 (FUN_00e980d3), 0xbd8b5 (FUN_00e9d8b5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe0c2a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00ec0c2a call 0xe816aa
00ec0c2f xor eax eax
00ec0c31 mov dword ptr [ecx] 0x118ef10
00ec0c37 mov dword ptr [ecx + 0x20] eax
00ec0c3a mov dword ptr [ecx + 0x28] eax
00ec0c3d mov dword ptr [ecx + 0x2c] eax
00ec0c40 mov dword ptr [ecx + 0x30] eax
00ec0c43 mov dword ptr [ecx + 0x34] eax
00ec0c46 mov dword ptr [ecx + 0x38] eax
00ec0c49 mov dword ptr [ecx + 0x3c] eax
00ec0c4c mov dword ptr [ecx + 0x40] eax
00ec0c4f mov word ptr [ecx + 0x44] ax
00ec0c53 mov dword ptr [ecx + 0x48] eax
00ec0c56 mov dword ptr [ecx + 0x50] eax
00ec0c59 mov byte ptr [ecx + 0x54] al
00ec0c5c mov dword ptr [ecx + 0x58] eax
00ec0c5f mov dword ptr [ecx + 0x5c] eax
00ec0c62 mov eax ecx
00ec0c64 mov dword ptr [ecx + 0x1c] 1
00ec0c6b mov dword ptr [ecx + 0x24] 3
00ec0c72 mov word ptr [ecx + 0x4c] 0x100
00ec0c78 ret
```

## Acceptance
The per-RVA result in [acceptance-t308.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t308.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-308` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
