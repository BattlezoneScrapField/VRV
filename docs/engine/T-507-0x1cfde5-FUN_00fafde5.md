# FUN_00fafde5 (0x1cfde5)

- Ticket: T-507
- RVA: `0x1cfde5` / VA: `0xfafde5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 333 bytes, decoded 333 bytes, 68 instructions
- Body SHA256: `c2101cc82fb568cec20474f7213b9c70c446610df4d798e718be8a011331bef4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-507-0x1cfde5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cfde5.txt`

<!-- procedure-contracts: 0x1cfde5 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (6 total): 0xfc2c6 (FUN_00edc20e), 0x118eb8 (unnamed), 0x1c7cec (unnamed), 0x1c7eb1 (unnamed), 0x1c9fa8 (FUN_00fa9ebd), 0x1ce051 (FUN_00fadf3a)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:66, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
A 68-instruction body over 333 retained bytes with 6 observed direct callers. Mnemonic profile: mov:66, xor:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xfc2c6 (FUN_00edc20e), 0x118eb8 (unnamed), 0x1c7cec (unnamed), 0x1c7eb1 (unnamed), 0x1c9fa8 (FUN_00fa9ebd), 0x1ce051 (FUN_00fadf3a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cfde5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 68 instructions)
```asm
00fafde5 xor eax eax
00fafde7 mov dword ptr [0x129a99c] eax
00fafdec mov dword ptr [0x129a998] eax
00fafdf1 mov dword ptr [0x129a9a4] eax
00fafdf6 mov dword ptr [0x129a9a0] eax
00fafdfb mov dword ptr [0x129a9ac] eax
00fafe00 mov dword ptr [0x129a9a8] eax
00fafe05 mov dword ptr [0x129a9b4] eax
00fafe0a mov dword ptr [0x129a9b0] eax
00fafe0f mov dword ptr [0x129a9bc] eax
00fafe14 mov dword ptr [0x129a9b8] eax
00fafe19 mov dword ptr [0x129aa00] eax
00fafe1e mov dword ptr [0x129a9c4] eax
00fafe23 mov dword ptr [0x129a9c0] eax
00fafe28 mov dword ptr [0x129a9cc] eax
00fafe2d mov dword ptr [0x129a9c8] eax
00fafe32 mov dword ptr [0x129a9d4] eax
00fafe37 mov dword ptr [0x129a9d0] eax
00fafe3c mov dword ptr [0x129a9d8] eax
00fafe41 mov dword ptr [0x129a61c] eax
00fafe46 mov dword ptr [0x129a618] eax
00fafe4b mov dword ptr [0x129a8e4] eax
00fafe50 mov dword ptr [0x129a8e0] eax
00fafe55 mov dword ptr [0x129a8ec] eax
00fafe5a mov dword ptr [0x129a8e8] eax
00fafe5f mov dword ptr [0x129a8f4] eax
00fafe64 mov dword ptr [0x129a8f0] eax
00fafe69 mov dword ptr [0x129a8fc] eax
00fafe6e mov dword ptr [0x129a8f8] eax
00fafe73 mov dword ptr [0x129a904] eax
00fafe78 mov dword ptr [0x129a900] eax
00fafe7d mov dword ptr [0x129a90c] eax
```

## Acceptance
The per-RVA result in [acceptance-t507.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t507.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-507` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
