# SetVolume (0xd3bcc)

- Ticket: T-604
- RVA: `0xd3bcc` / VA: `0xeb3bcc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 20 bytes, decoded 20 bytes, 7 instructions
- Body SHA256: `cf151a06c279c31a1056891b5c56048692fd20d376b3e9c2f66016dc8e85c640`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3bcc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3bcc.txt`

<!-- procedure-contracts: 0xd3bcc -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_direct": 1}`
- Mnemonic profile: mov:3, push:1, movss:1, pop:1, jmp:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 3
- Image immediates referenced: 0xed382e

## Supported behavioral claims
A 7-instruction body over 20 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, push:1, movss:1, pop:1, jmp:1. Branch census: {"jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd3bcc; no runtime behavior is claimed.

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
00eb3bcc push ebp
00eb3bcd mov ebp esp
00eb3bcf mov dl byte ptr [ebp + 0x10]
00eb3bd2 movss xmm1 dword ptr [ebp + 0xc]
00eb3bd7 mov ecx dword ptr [ebp + 8]
00eb3bda pop ebp
00eb3bdb jmp 0xed382e
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
