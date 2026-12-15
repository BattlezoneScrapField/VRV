# FUN_00eb1e6e (0xd1e6e)

- Ticket: T-337
- RVA: `0xd1e6e` / VA: `0xeb1e6e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 23 instructions
- Body SHA256: `d92324ce202ece75f415e066afce07595dd4b1530cd4ae99c3c154b587a1f1e9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xd1e6e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd1e6e.txt`

<!-- procedure-contracts: 0xd1e6e -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xd1e56 (FUN_00eb1e56)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xeb1e9e, 0xe5458d, 0xeb1e56, 0xeb1ea0

## Supported behavioral claims
This body a 23-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xd1e56 (FUN_00eb1e56). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd1e6e; no runtime behavior is claimed.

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
00eb1e6e push ebp
00eb1e6f mov ebp esp
00eb1e71 push ecx
00eb1e72 push esi
00eb1e73 push 0x64
00eb1e75 mov ecx 0x14b3390
00eb1e7a call 0x110c613
00eb1e7f mov esi eax
00eb1e81 mov dword ptr [ebp - 4] esi
00eb1e84 test esi esi
00eb1e86 je 0xeb1e9e
00eb1e88 push 0x64
00eb1e8a push 0
00eb1e8c push esi
00eb1e8d call 0xe5458d
00eb1e92 add esp 0xc
00eb1e95 mov ecx esi
00eb1e97 call 0xeb1e56
00eb1e9c jmp 0xeb1ea0
00eb1e9e xor eax eax
00eb1ea0 pop esi
00eb1ea1 leave
00eb1ea2 ret
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
