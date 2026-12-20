# FUN_00fbd4ab (0x1dd4ab)

- Ticket: T-640
- RVA: `0x1dd4ab` / VA: `0xfbd4ab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 6 instructions
- Body SHA256: `db9fbeb56cffa9d28f5ab881a8eb9184b9fd57631e37f70d3623e99add707c2a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-640-0x1dd4ab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dd4ab.txt`

<!-- procedure-contracts: 0x1dd4ab -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x1e340f (FUN_00fc32e6), 0x1e513a (FUN_00fc445d)
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: cmp:1, jne:1, or:1, ret:1, mov:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123dc48, 0xfbd4bb, 0xfc0187

## Supported behavioral claims
A 6-instruction body over 27 retained bytes with 2 observed direct callers. Mnemonic profile: cmp:1, jne:1, or:1, ret:1, mov:1, jmp:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1e340f (FUN_00fc32e6), 0x1e513a (FUN_00fc445d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dd4ab; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 6 instructions)
```asm
00fbd4ab cmp dword ptr [0x123dc48] 0xfffffc22
00fbd4b5 jne 0xfbd4bb
00fbd4b7 or eax 0xffffffff
00fbd4ba ret
00fbd4bb mov cl byte ptr [0x12a1a56]
00fbd4c1 jmp 0xfc0187
```

## Acceptance
The per-RVA result in [acceptance-t640.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t640.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-640` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
