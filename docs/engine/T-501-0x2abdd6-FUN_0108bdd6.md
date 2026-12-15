# FUN_0108bdd6 (0x2abdd6)

- Ticket: T-501
- RVA: `0x2abdd6` / VA: `0x108bdd6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 60 bytes, decoded 60 bytes, 19 instructions
- Body SHA256: `9d03820e1e73d77cff7dadd29083529303d98f4033f9d290b5ac58bafdd94548`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-501-0x2abdd6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2abdd6.txt`

<!-- procedure-contracts: 0x2abdd6 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x1e47e5 (FUN_00fc445d), 0x1e482f (FUN_00fc445d), 0x1e546d (FUN_00fc445d)
- Branch census: `{"jumps_conditional": 1, "jumps_indirect": 1, "returns": 8}`
- Mnemonic profile: mov:8, ret:8, cmp:1, ja:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x108be0c, 0x108be12, 0x11cbba0, 0x11cbb94, 0x11cbbb8, 0x11cbba8, 0x11cbbd8, 0x11cbbcc

## Supported behavioral claims
A 19-instruction body over 60 retained bytes with 3 observed direct callers. Mnemonic profile: mov:8, ret:8, cmp:1, ja:1, jmp:1. Branch census: {"jumps_conditional": 1, "jumps_indirect": 1, "returns": 8}. Resolved callees (sample): none. Direct callers (sample): 0x1e47e5 (FUN_00fc445d), 0x1e482f (FUN_00fc445d), 0x1e546d (FUN_00fc445d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2abdd6; no runtime behavior is claimed.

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
0108bdd6 cmp ecx 7
0108bdd9 ja 0x108be0c
0108bddb jmp dword ptr [ecx*4 + 0x108be12]
0108bde2 mov eax 0x11cbba0
0108bde7 ret
0108bde8 mov eax 0x11cbb94
0108bded ret
0108bdee mov eax 0x11cbbb8
0108bdf3 ret
0108bdf4 mov eax 0x11cbba8
0108bdf9 ret
0108bdfa mov eax 0x11cbbd8
0108bdff ret
0108be00 mov eax 0x11cbbcc
0108be05 ret
0108be06 mov eax 0x11cbbec
0108be0b ret
0108be0c mov eax 0x118d924
0108be11 ret
```

## Acceptance
The per-RVA result in [acceptance-t501.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t501.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-501` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
