# FUN_0108bd7e (0x2abd7e)

- Ticket: T-505
- RVA: `0x2abd7e` / VA: `0x108bd7e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 17 instructions
- Body SHA256: `cee450c1ca07db9b3df8aca660cd619311fd0e5aa12a299ba1f3096cee860744`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-505-0x2abd7e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2abd7e.txt`

<!-- procedure-contracts: 0x2abd7e -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x1e47df (FUN_00fc445d), 0x1e4829 (FUN_00fc445d), 0x1e5467 (FUN_00fc445d)
- Branch census: `{"jumps_conditional": 1, "jumps_indirect": 1, "returns": 7}`
- Mnemonic profile: mov:7, ret:7, cmp:1, ja:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x108bdae, 0x108bdb6, 0x11cbbe4, 0x11cbc08, 0x11cbbfc, 0x11cbc58, 0x11cbbcc, 0x11cbbec

## Supported behavioral claims
A 17-instruction body over 54 retained bytes with 3 observed direct callers. Mnemonic profile: mov:7, ret:7, cmp:1, ja:1, jmp:1. Branch census: {"jumps_conditional": 1, "jumps_indirect": 1, "returns": 7}. Resolved callees (sample): none. Direct callers (sample): 0x1e47df (FUN_00fc445d), 0x1e4829 (FUN_00fc445d), 0x1e5467 (FUN_00fc445d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2abd7e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
0108bd7e cmp ecx 7
0108bd81 ja 0x108bdae
0108bd83 jmp dword ptr [ecx*4 + 0x108bdb6]
0108bd8a mov eax 0x11cbbe4
0108bd8f ret
0108bd90 mov eax 0x11cbc08
0108bd95 ret
0108bd96 mov eax 0x11cbbfc
0108bd9b ret
0108bd9c mov eax 0x11cbc58
0108bda1 ret
0108bda2 mov eax 0x11cbbcc
0108bda7 ret
0108bda8 mov eax 0x11cbbec
0108bdad ret
0108bdae mov eax 0x118d924
0108bdb3 ret
```

## Acceptance
The per-RVA result in [acceptance-t505.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t505.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-505` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
