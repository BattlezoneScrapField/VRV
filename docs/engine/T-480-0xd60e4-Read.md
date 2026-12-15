# Read (0xd60e4)

- Ticket: T-480
- RVA: `0xd60e4` / VA: `0xeb60e4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 33 bytes, decoded 33 bytes, 13 instructions
- Body SHA256: `3c4e52bbc6875ead107ce567422511af1f217148545932c9ef37356c05797c02`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-480-0xd60e4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd60e4.txt`

<!-- procedure-contracts: 0xd60e4 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, test:1, je:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb6101, 0x1185e00

## Supported behavioral claims
A 13-instruction body over 33 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, test:1, je:1, call:1, pop:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd60e4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00eb60e4 push ebp
00eb60e5 mov ebp esp
00eb60e7 mov ecx dword ptr [0x12a2e34]
00eb60ed test ecx ecx
00eb60ef je 0xeb6101
00eb60f1 mov eax dword ptr [ecx]
00eb60f3 push 0x1185e00
00eb60f8 push dword ptr [ebp + 0xc]
00eb60fb push dword ptr [ebp + 8]
00eb60fe call dword ptr [eax + 0x60]
00eb6101 mov al 1
00eb6103 pop ebp
00eb6104 ret
```

## Acceptance
The per-RVA result in [acceptance-t480.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t480.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-480` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
