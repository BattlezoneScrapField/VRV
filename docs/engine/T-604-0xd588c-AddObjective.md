# AddObjective (0xd588c)

- Ticket: T-604
- RVA: `0xd588c` / VA: `0xeb588c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 12 instructions
- Body SHA256: `a152a858ce78357a413d8b767a120d5e54eeabdc5513e18e03d4b8eeabfce6ba`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd588c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd588c.txt`

<!-- procedure-contracts: 0xd588c -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_direct": 1}`
- Mnemonic profile: mov:5, push:1, movss:1, or:1, and:1, cmovne:1, pop:1, jmp:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 4
- Image immediates referenced: 0xf858ef

## Supported behavioral claims
A 12-instruction body over 35 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:1, movss:1, or:1, and:1, cmovne:1, pop:1, jmp:1. Branch census: {"jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd588c; no runtime behavior is claimed.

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
00eb588c push ebp
00eb588d mov ebp esp
00eb588f mov eax dword ptr [ebp + 0xc]
00eb5892 mov ecx 0xff000000
00eb5897 movss xmm2 dword ptr [ebp + 0x10]
00eb589c mov edx eax
00eb589e or edx ecx
00eb58a0 and eax ecx
00eb58a2 mov ecx dword ptr [ebp + 8]
00eb58a5 cmovne edx dword ptr [ebp + 0xc]
00eb58a9 pop ebp
00eb58aa jmp 0xf858ef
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
