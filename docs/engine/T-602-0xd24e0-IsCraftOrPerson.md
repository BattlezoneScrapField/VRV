# IsCraftOrPerson (0xd24e0)

- Ticket: T-602
- RVA: `0xd24e0` / VA: `0xeb24e0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 24 instructions
- Body SHA256: `7b78a0dc96c36e8f3fed922b05d81c6f7b72f7ca402dabec47e3927797dde1bf`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd24e0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd24e0.txt`

<!-- procedure-contracts: 0xd24e0 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, call:3, test:3, push:2, jne:2, pop:2, xor:1, jmp:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb24f6, 0xeb2514, 0xeb2512, 0xeb24f2

## Supported behavioral claims
A 24-instruction body over 55 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, call:3, test:3, push:2, jne:2, pop:2, xor:1, jmp:1, je:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd24e0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00eb24e0 push ebp
00eb24e1 mov ebp esp
00eb24e3 mov ecx dword ptr [ebp + 8]
00eb24e6 push esi
00eb24e7 call 0xdeb37d
00eb24ec mov esi eax
00eb24ee test esi esi
00eb24f0 jne 0xeb24f6
00eb24f2 xor al al
00eb24f4 jmp 0xeb2514
00eb24f6 mov eax dword ptr [esi]
00eb24f8 mov ecx esi
00eb24fa call dword ptr [eax + 0xcc]
00eb2500 test al al
00eb2502 jne 0xeb2512
00eb2504 mov eax dword ptr [esi]
00eb2506 mov ecx esi
00eb2508 call dword ptr [eax + 0xd4]
00eb250e test al al
00eb2510 je 0xeb24f2
00eb2512 mov al 1
00eb2514 pop esi
00eb2515 pop ebp
00eb2516 ret
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
