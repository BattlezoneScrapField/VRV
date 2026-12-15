# FUN_00f7cfcc (0x19cfcc)

- Ticket: T-338
- RVA: `0x19cfcc` / VA: `0xf7cfcc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 32 bytes, decoded 32 bytes, 5 instructions
- Body SHA256: `299ac2981b75e958bcf8006542fb3a92181d0b8b8f825a478c8388e8f2ac8cf1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x19cfcc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19cfcc.txt`

<!-- procedure-contracts: 0x19cfcc -->

## Observed static contract
- Direct callees observed: 0x19673a (FUN_00f7673a), 0x1bbba7 (FUN_00f9bba7)
- Direct callers observed (1 total): 0x19fc80 (FUN_00f7f9bb)
- Branch census: `{"calls_direct": 2, "jumps_direct": 1}`
- Mnemonic profile: mov:2, call:2, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf7673a, 0xf9bba7, 0xf844ef

## Supported behavioral claims
This body a 5-instruction body over 32 retained bytes with 1 observed direct callers. Mnemonic profile: mov:2, call:2, jmp:1. Branch census: {"calls_direct": 2, "jumps_direct": 1}. Resolved callees (sample): 0x19673a (FUN_00f7673a), 0x1bbba7 (FUN_00f9bba7). Direct callers (sample): 0x19fc80 (FUN_00f7f9bb). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x19cfcc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 5 instructions)
```asm
00f7cfcc mov dword ptr [0x126ed70] 0x19
00f7cfd6 mov byte ptr [0x126e1d6] 0
00f7cfdd call 0xf7673a
00f7cfe2 call 0xf9bba7
00f7cfe7 jmp 0xf844ef
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
