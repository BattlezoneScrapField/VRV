# FUN_00f2efc3 (0x14efc3)

- Ticket: T-642
- RVA: `0x14efc3` / VA: `0xf2efc3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 22 bytes, decoded 22 bytes, 7 instructions
- Body SHA256: `cccc65530f2a36cc5b54b55cdbab69bb6f930cee050e8857881c5db80dc57f0d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-642-0x14efc3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14efc3.txt`

<!-- procedure-contracts: 0x14efc3 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x119d63 (FUN_00ef9cf5), 0x11b556 (FUN_00efb373)
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:2, test:1, je:1, movss:1, jmp:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 0
- Image immediates referenced: 0xf2efd8, 0xdfca6a

## Supported behavioral claims
A 7-instruction body over 22 retained bytes with 2 observed direct callers. Mnemonic profile: mov:2, test:1, je:1, movss:1, jmp:1, ret:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x119d63 (FUN_00ef9cf5), 0x11b556 (FUN_00efb373). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x14efc3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 7 instructions)
```asm
00f2efc3 mov eax ecx
00f2efc5 mov ecx dword ptr [0x126d8a0]
00f2efcb test ecx ecx
00f2efcd je 0xf2efd8
00f2efcf movss xmm1 dword ptr [eax]
00f2efd3 jmp 0xdfca6a
00f2efd8 ret
```

## Acceptance
The per-RVA result in [acceptance-t642.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t642.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-642` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
