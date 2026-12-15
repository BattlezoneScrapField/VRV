# FUN_00deff86 (0xff86)

- Ticket: T-333
- RVA: `0xff86` / VA: `0xdeff86`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 62 bytes, decoded 62 bytes, 23 instructions
- Body SHA256: `e9ae7cccd8af08b5b40bc4858128cc2ee70625cfc30af6d4f6d236a25c99915b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xff86.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xff86.txt`

<!-- procedure-contracts: 0xff86 -->

## Observed static contract
- Direct callees observed: 0xe6af8 (FUN_00ec6af8), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:5, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x118c980, 0xec6af8, 0xdeffbd, 0xdeffb0, 0x110c88b, 0xdeffbd, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 62 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:5, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xe6af8 (FUN_00ec6af8), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xff86; no runtime behavior is claimed.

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
00deff86 push ebp
00deff87 mov ebp esp
00deff89 push esi
00deff8a mov esi ecx
00deff8c mov dword ptr [esi] 0x118c980
00deff92 call 0xec6af8
00deff97 test byte ptr [ebp + 8] 1
00deff9b je 0xdeffbd
00deff9d test byte ptr [ebp + 8] 4
00deffa1 jne 0xdeffb0
00deffa3 push esi
00deffa4 mov ecx 0x14b33e8
00deffa9 call 0x110c88b
00deffae jmp 0xdeffbd
00deffb0 push 0x158
00deffb5 push esi
00deffb6 call 0xdeabb0
00deffbb pop ecx
00deffbc pop ecx
00deffbd mov eax esi
00deffbf pop esi
00deffc0 pop ebp
00deffc1 ret 4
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
