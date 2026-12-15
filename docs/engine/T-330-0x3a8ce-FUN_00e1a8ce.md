# FUN_00e1a8ce (0x3a8ce)

- Ticket: T-330
- RVA: `0x3a8ce` / VA: `0xe1a8ce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 38 bytes, decoded 38 bytes, 16 instructions
- Body SHA256: `161f3becbc8808235891627ed85c379eb4aaf84c7ef8f1addad0eb19ee6a193c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x3a8ce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3a8ce.txt`

<!-- procedure-contracts: 0x3a8ce -->

## Observed static contract
- Direct callees observed: 0x3aa09 (FUN_00e1aa09), 0xb26e (FUN_00deb26e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:7, mov:2, call:2, pop:2, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe1aa09, 0xdeb26e

## Supported behavioral claims
This body a 16-instruction body over 38 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:2, call:2, pop:2, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x3aa09 (FUN_00e1aa09), 0xb26e (FUN_00deb26e). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3a8ce; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00e1a8ce push ebp
00e1a8cf mov ebp esp
00e1a8d1 push ecx
00e1a8d2 mov eax dword ptr [0x16bbad4]
00e1a8d7 push eax
00e1a8d8 push dword ptr [eax]
00e1a8da lea eax [ebp - 4]
00e1a8dd push eax
00e1a8de call 0xe1aa09
00e1a8e3 push 0x18
00e1a8e5 push dword ptr [0x16bbad4]
00e1a8eb call 0xdeb26e
00e1a8f0 pop ecx
00e1a8f1 pop ecx
00e1a8f2 leave
00e1a8f3 ret
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
