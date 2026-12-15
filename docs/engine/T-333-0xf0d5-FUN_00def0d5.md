# FUN_00def0d5 (0xf0d5)

- Ticket: T-333
- RVA: `0xf0d5` / VA: `0xdef0d5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 62 bytes, decoded 62 bytes, 23 instructions
- Body SHA256: `70502560d6cb8fdc56a9c38d607ac8207d9ae7b9b10774b4694a2d7492d8e252`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xf0d5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf0d5.txt`

<!-- procedure-contracts: 0xf0d5 -->

## Observed static contract
- Direct callees observed: 0xe6af8 (FUN_00ec6af8), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:5, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1189b74, 0xec6af8, 0xdef10c, 0xdef0ff, 0x110c88b, 0xdef10c, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 62 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:5, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xe6af8 (FUN_00ec6af8), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf0d5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00def0d5 push ebp
00def0d6 mov ebp esp
00def0d8 push esi
00def0d9 mov esi ecx
00def0db mov dword ptr [esi] 0x1189b74
00def0e1 call 0xec6af8
00def0e6 test byte ptr [ebp + 8] 1
00def0ea je 0xdef10c
00def0ec test byte ptr [ebp + 8] 4
00def0f0 jne 0xdef0ff
00def0f2 push esi
00def0f3 mov ecx 0x14ad390
00def0f8 call 0x110c88b
00def0fd jmp 0xdef10c
00def0ff push 0x158
00def104 push esi
00def105 call 0xdeabb0
00def10a pop ecx
00def10b pop ecx
00def10c mov eax esi
00def10e pop esi
00def10f pop ebp
00def110 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
