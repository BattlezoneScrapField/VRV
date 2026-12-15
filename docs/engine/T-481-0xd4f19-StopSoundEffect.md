# StopSoundEffect (0xd4f19)

- Ticket: T-481
- RVA: `0xd4f19` / VA: `0xeb4f19`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 18 bytes, decoded 18 bytes, 9 instructions
- Body SHA256: `22884280aa3c3b541605fc1023b0d30071e956e42ed922ae9498e0ccb99efc50`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-481-0xd4f19.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4f19.txt`

<!-- procedure-contracts: 0xd4f19 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:2, pop:2, push:1, test:1, je:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb4f29, 0xed3a43

## Supported behavioral claims
A 9-instruction body over 18 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, pop:2, push:1, test:1, je:1, jmp:1, ret:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4f19; no runtime behavior is claimed.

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
00eb4f19 push ebp
00eb4f1a mov ebp esp
00eb4f1c mov ecx dword ptr [ebp + 8]
00eb4f1f test ecx ecx
00eb4f21 je 0xeb4f29
00eb4f23 pop ebp
00eb4f24 jmp 0xed3a43
00eb4f29 pop ebp
00eb4f2a ret
```

## Acceptance
The per-RVA result in [acceptance-t481.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t481.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-481` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
