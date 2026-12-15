# FUN_00ed8ab1 (0xf8ab1)

- Ticket: T-496
- RVA: `0xf8ab1` / VA: `0xed8ab1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 164 bytes, decoded 164 bytes, 38 instructions
- Body SHA256: `481d6cf93bf4d7d68a1e9eb06206886e6ff18fd3321c620cf552832d083b13d7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-496-0xf8ab1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf8ab1.txt`

<!-- procedure-contracts: 0xf8ab1 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (11 total): 0xf6dd7 (FUN_00ed6bf6), 0xf6e9e (FUN_00ed6bf6), 0xf705d (FUN_00ed7040), 0x1d18e9 (FUN_00fb17ad), 0x1e02d8 (FUN_00fc029d), 0x1ef6e8 (FUN_00fcf68d), 0x1f1154 (FUN_00fd10e7), 0x1f383b (FUN_00fd3831)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:20, movss:11, and:6, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
A 38-instruction body over 164 retained bytes with 11 observed direct callers. Mnemonic profile: mov:20, movss:11, and:6, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xf6dd7 (FUN_00ed6bf6), 0xf6e9e (FUN_00ed6bf6), 0xf705d (FUN_00ed7040), 0x1d18e9 (FUN_00fb17ad), 0x1e02d8 (FUN_00fc029d), 0x1ef6e8 (FUN_00fcf68d). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xf8ab1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 38 instructions)
```asm
00ed8ab1 and dword ptr [ecx + 0x4c] 0
00ed8ab5 and dword ptr [ecx + 0x54] 0
00ed8ab9 and dword ptr [ecx + 0x5c] 0
00ed8abd mov dword ptr [ecx + 0x50] 0x7149f2ca
00ed8ac4 mov dword ptr [ecx + 0x58] 0x7149f2ca
00ed8acb mov dword ptr [ecx + 0x60] 0x7149f2ca
00ed8ad2 movss xmm0 dword ptr [0x65ee34c]
00ed8ada movss dword ptr [ecx + 0x40] xmm0
00ed8adf movss xmm0 dword ptr [0x65ee350]
00ed8ae7 movss dword ptr [ecx + 0x44] xmm0
00ed8aec movss xmm0 dword ptr [0x65ee354]
00ed8af4 movss dword ptr [ecx + 0x48] xmm0
00ed8af9 movss xmm0 dword ptr [ecx + 0x40]
00ed8afe movss dword ptr [ecx + 0x34] xmm0
00ed8b03 mov eax dword ptr [ecx + 0x44]
00ed8b06 mov dword ptr [ecx + 0x38] eax
00ed8b09 mov eax dword ptr [ecx + 0x48]
00ed8b0c mov dword ptr [ecx + 0x3c] eax
00ed8b0f movss dword ptr [ecx + 0x28] xmm0
00ed8b14 mov eax dword ptr [ecx + 0x38]
00ed8b17 mov dword ptr [ecx + 0x2c] eax
00ed8b1a mov eax dword ptr [ecx + 0x3c]
00ed8b1d mov dword ptr [ecx + 0x30] eax
00ed8b20 movss dword ptr [ecx + 0x1c] xmm0
00ed8b25 mov eax dword ptr [ecx + 0x2c]
00ed8b28 mov dword ptr [ecx + 0x20] eax
00ed8b2b mov eax dword ptr [ecx + 0x30]
00ed8b2e mov dword ptr [ecx + 0x24] eax
00ed8b31 movss dword ptr [ecx + 0x10] xmm0
00ed8b36 mov eax dword ptr [ecx + 0x20]
00ed8b39 mov dword ptr [ecx + 0x14] eax
00ed8b3c mov eax dword ptr [ecx + 0x24]
```

## Acceptance
The per-RVA result in [acceptance-t496.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t496.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-496` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
