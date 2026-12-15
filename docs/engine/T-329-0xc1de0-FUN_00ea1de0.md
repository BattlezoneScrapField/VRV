# FUN_00ea1de0 (0xc1de0)

- Ticket: T-329
- RVA: `0xc1de0` / VA: `0xea1de0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 25 instructions
- Body SHA256: `fa25ec9637d3793c008b9224e856acd24849b6007e1ead8da17c122faa5bd784`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0xc1de0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc1de0.txt`

<!-- procedure-contracts: 0xc1de0 -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xca5a1 (FUN_00eaa5a1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:7, call:3, test:1, je:1, add:1, jmp:1, xor:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xea1e16, 0xe5458d, 0xeaa5a1, 0x1189c74, 0xea1e18

## Supported behavioral claims
This body a 25-instruction body over 61 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:7, call:3, test:1, je:1, add:1, jmp:1, xor:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xca5a1 (FUN_00eaa5a1). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc1de0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00ea1de0 push ebp
00ea1de1 mov ebp esp
00ea1de3 push ecx
00ea1de4 push esi
00ea1de5 push 0x7c
00ea1de7 mov ecx 0x14ad448
00ea1dec call 0x110c613
00ea1df1 mov esi eax
00ea1df3 mov dword ptr [ebp - 4] esi
00ea1df6 test esi esi
00ea1df8 je 0xea1e16
00ea1dfa push 0x7c
00ea1dfc push 0
00ea1dfe push esi
00ea1dff call 0xe5458d
00ea1e04 add esp 0xc
00ea1e07 mov ecx esi
00ea1e09 call 0xeaa5a1
00ea1e0e mov dword ptr [esi] 0x1189c74
00ea1e14 jmp 0xea1e18
00ea1e16 xor esi esi
00ea1e18 mov eax esi
00ea1e1a pop esi
00ea1e1b leave
00ea1e1c ret
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
