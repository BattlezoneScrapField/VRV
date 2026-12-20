# FUN_00efdbf0 (0x11dbf0)

- Ticket: T-638
- RVA: `0x11dbf0` / VA: `0xefdbf0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 25 bytes, decoded 25 bytes, 9 instructions
- Body SHA256: `a7d5223c52743986c5b284f47623201a6988e12a2a8cfe53e8a78fbf6114916d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-638-0x11dbf0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11dbf0.txt`

<!-- procedure-contracts: 0x11dbf0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x117250 (FUN_00ef70c4), 0x1a97b9 (FUN_00f896fc)
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:2, test:1, je:1, jmp:1, xor:1, cmp:1, sete:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xefdbfe, 0xefdc00

## Supported behavioral claims
A 9-instruction body over 25 retained bytes with 2 observed direct callers. Mnemonic profile: mov:2, test:1, je:1, jmp:1, xor:1, cmp:1, sete:1, ret:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x117250 (FUN_00ef70c4), 0x1a97b9 (FUN_00f896fc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11dbf0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00efdbf0 mov eax dword ptr [0x14b8530]
00efdbf5 test eax eax
00efdbf7 je 0xefdbfe
00efdbf9 mov eax dword ptr [eax + 0x18]
00efdbfc jmp 0xefdc00
00efdbfe xor eax eax
00efdc00 cmp eax 0x23c19271
00efdc05 sete al
00efdc08 ret
```

## Acceptance
The per-RVA result in [acceptance-t638.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t638.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-638` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
