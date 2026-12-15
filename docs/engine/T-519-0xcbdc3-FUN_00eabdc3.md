# FUN_00eabdc3 (0xcbdc3)

- Ticket: T-519
- RVA: `0xcbdc3` / VA: `0xeabdc3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 14 bytes, decoded 14 bytes, 4 instructions
- Body SHA256: `7b15c86992aee5b4d2389e22f7b06d09a72ebb93672605e36c9e5d1c9847b9f4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-519-0xcbdc3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcbdc3.txt`

<!-- procedure-contracts: 0xcbdc3 -->

## Observed static contract
- Direct callees observed: 0xa16aa (FUN_00e816aa)
- Direct callers observed (2 total): 0xae8e3 (FUN_00e8e8e3), 0xcbdbb (FUN_00eabd96)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe816aa, 0x118b600

## Supported behavioral claims
A 4-instruction body over 14 retained bytes with 2 observed direct callers. Mnemonic profile: mov:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xa16aa (FUN_00e816aa). Direct callers (sample): 0xae8e3 (FUN_00e8e8e3), 0xcbdbb (FUN_00eabd96). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcbdc3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 4 instructions)
```asm
00eabdc3 call 0xe816aa
00eabdc8 mov dword ptr [ecx] 0x118b600
00eabdce mov eax ecx
00eabdd0 ret
```

## Acceptance
The per-RVA result in [acceptance-t519.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t519.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-519` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
