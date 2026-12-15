# FUN_00dee09d (0xe09d)

- Ticket: T-472
- RVA: `0xe09d` / VA: `0xdee09d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 48 bytes, decoded 48 bytes, 14 instructions
- Body SHA256: `53aa8ae15a438deef7f725a5ffd4565b5d0ae6ecb5d75c66ef703a30a4dfa135`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-472-0xe09d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe09d.txt`

<!-- procedure-contracts: 0xe09d -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (26 total): 0xb1511 (FUN_00e913ad), 0xb24a8 (FUN_00e92337), 0xc1f09 (FUN_00ea1e1d), 0xc2435 (FUN_00ea233f), 0xd895b (AtTerminal), 0xdaa16 (FUN_00eba93c), 0xdb7f7 (FUN_00ebb71d), 0x10b70d (unnamed)
- Branch census: `{"returns": 1}`
- Mnemonic profile: add:3, lea:2, sar:2, movzx:2, shl:2, mov:1, imul:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123d730

## Supported behavioral claims
A 14-instruction body over 48 retained bytes with 26 observed direct callers. Mnemonic profile: add:3, lea:2, sar:2, movzx:2, shl:2, mov:1, imul:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xb1511 (FUN_00e913ad), 0xb24a8 (FUN_00e92337), 0xc1f09 (FUN_00ea1e1d), 0xc2435 (FUN_00ea233f), 0xd895b (AtTerminal), 0xdaa16 (FUN_00eba93c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe09d; no runtime behavior is claimed.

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
00dee09d lea eax [edx - 0x800]
00dee0a3 sar eax 4
00dee0a6 movzx edx al
00dee0a9 mov eax dword ptr [0x123d730]
00dee0ae shl eax 8
00dee0b1 add edx eax
00dee0b3 lea eax [ecx - 0x800]
00dee0b9 sar eax 4
00dee0bc movzx eax al
00dee0bf shl edx 8
00dee0c2 add edx eax
00dee0c4 imul eax edx 0xc
00dee0c7 add eax 0x63ad8a0
00dee0cc ret
```

## Acceptance
The per-RVA result in [acceptance-t472.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t472.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-472` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
