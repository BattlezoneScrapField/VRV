# FUN_00fc9dcf (0x1e9dcf)

- Ticket: T-607
- RVA: `0x1e9dcf` / VA: `0xfc9dcf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 30 bytes, decoded 30 bytes, 12 instructions
- Body SHA256: `376d0f7653684d3fe236bb2ab91234ecd881fd9a431ea89b833213c09dd5391f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1e9dcf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e9dcf.txt`

<!-- procedure-contracts: 0x1e9dcf -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x1d46ab (FUN_00fb451e), 0x1db6be (FUN_00fbb579), 0x1ead96 (FUN_00fcad84)
- Branch census: `{"jumps_conditional": 2, "jumps_direct": 1, "returns": 2}`
- Mnemonic profile: mov:3, cmp:2, ret:2, jmp:1, je:1, add:1, jne:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfc9de3, 0xfc9dea, 0xfc9ddc

## Supported behavioral claims
A 12-instruction body over 30 retained bytes with 3 observed direct callers. Mnemonic profile: mov:3, cmp:2, ret:2, jmp:1, je:1, add:1, jne:1, xor:1. Branch census: {"jumps_conditional": 2, "jumps_direct": 1, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0x1d46ab (FUN_00fb451e), 0x1db6be (FUN_00fbb579), 0x1ead96 (FUN_00fcad84). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e9dcf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00fc9dcf mov eax dword ptr [0x16adcf8]
00fc9dd4 mov edx dword ptr [0x16adcfc]
00fc9dda jmp 0xfc9de3
00fc9ddc cmp dword ptr [eax] ecx
00fc9dde je 0xfc9dea
00fc9de0 add eax 4
00fc9de3 cmp eax edx
00fc9de5 jne 0xfc9ddc
00fc9de7 xor al al
00fc9de9 ret
00fc9dea mov al 1
00fc9dec ret
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
