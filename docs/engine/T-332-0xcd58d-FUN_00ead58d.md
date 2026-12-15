# FUN_00ead58d (0xcd58d)

- Ticket: T-332
- RVA: `0xcd58d` / VA: `0xead58d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 23 instructions
- Body SHA256: `9b4d9dc935fd4b4f922e7baa490923a7312e1b67e1a14d4d4ab634273ee39eef`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xcd58d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcd58d.txt`

<!-- procedure-contracts: 0xcd58d -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xcd53d (FUN_00ead53d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xead5bd, 0xe5458d, 0xead53d, 0xead5bf

## Supported behavioral claims
This body a 23-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xcd53d (FUN_00ead53d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcd58d; no runtime behavior is claimed.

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
00ead58d push ebp
00ead58e mov ebp esp
00ead590 push ecx
00ead591 push esi
00ead592 push 0x54
00ead594 mov ecx 0x14ae800
00ead599 call 0x110c613
00ead59e mov esi eax
00ead5a0 mov dword ptr [ebp - 4] esi
00ead5a3 test esi esi
00ead5a5 je 0xead5bd
00ead5a7 push 0x54
00ead5a9 push 0
00ead5ab push esi
00ead5ac call 0xe5458d
00ead5b1 add esp 0xc
00ead5b4 mov ecx esi
00ead5b6 call 0xead53d
00ead5bb jmp 0xead5bf
00ead5bd xor eax eax
00ead5bf pop esi
00ead5c0 leave
00ead5c1 ret
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
