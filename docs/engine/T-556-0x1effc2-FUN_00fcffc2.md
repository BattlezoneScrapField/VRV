# FUN_00fcffc2 (0x1effc2)

- Ticket: T-556
- RVA: `0x1effc2` / VA: `0xfcffc2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 15 bytes, decoded 15 bytes, 4 instructions
- Body SHA256: `c193c22960609320f6205bbf0ad3d5b7f0d09078a101650e944ee3eac6583bf1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-556-0x1effc2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1effc2.txt`

<!-- procedure-contracts: 0x1effc2 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (5 total): 0x13cc45 (FUN_00f1cb00), 0x154f62 (FUN_00f34f2d), 0x16cf45 (FUN_00f4cd13), 0x189ea6 (FUN_00f69dbc), 0x18a3f8 (FUN_00f6a323)
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: test:1, je:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfcffd0

## Supported behavioral claims
A 4-instruction body over 15 retained bytes with 5 observed direct callers. Mnemonic profile: test:1, je:1, and:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x13cc45 (FUN_00f1cb00), 0x154f62 (FUN_00f34f2d), 0x16cf45 (FUN_00f4cd13), 0x189ea6 (FUN_00f69dbc), 0x18a3f8 (FUN_00f6a323). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1effc2; no runtime behavior is claimed.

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
00fcffc2 test ecx ecx
00fcffc4 je 0xfcffd0
00fcffc6 and dword ptr [ecx + 0x2e8] 0xffffff3f
00fcffd0 ret
```

## Acceptance
The per-RVA result in [acceptance-t556.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t556.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-556` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
