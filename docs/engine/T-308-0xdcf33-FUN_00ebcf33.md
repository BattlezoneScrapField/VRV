# FUN_00ebcf33 (0xdcf33)

- Ticket: T-308
- RVA: `0xdcf33` / VA: `0xebcf33`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 25 instructions
- Body SHA256: `d3c49e9489f64d14ae193152b9077142a691bdb2ea61aaf2a2f4f5654fda4324`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-308-0xdcf33.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdcf33.txt`

<!-- procedure-contracts: 0xdcf33 -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xca5a1 (FUN_00eaa5a1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:7, call:3, test:1, je:1, add:1, jmp:1, xor:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xebcf69, 0xe5458d, 0xeaa5a1, 0x118dec0, 0xebcf6b

## Supported behavioral claims
This body a 25-instruction body over 61 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:7, call:3, test:1, je:1, add:1, jmp:1, xor:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xca5a1 (FUN_00eaa5a1). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdcf33; no runtime behavior is claimed.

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
00ebcf33 push ebp
00ebcf34 mov ebp esp
00ebcf36 push ecx
00ebcf37 push esi
00ebcf38 push 0x7c
00ebcf3a mov ecx 0x14b35f8
00ebcf3f call 0x110c613
00ebcf44 mov esi eax
00ebcf46 mov dword ptr [ebp - 4] esi
00ebcf49 test esi esi
00ebcf4b je 0xebcf69
00ebcf4d push 0x7c
00ebcf4f push 0
00ebcf51 push esi
00ebcf52 call 0xe5458d
00ebcf57 add esp 0xc
00ebcf5a mov ecx esi
00ebcf5c call 0xeaa5a1
00ebcf61 mov dword ptr [esi] 0x118dec0
00ebcf67 jmp 0xebcf6b
00ebcf69 xor esi esi
00ebcf6b mov eax esi
00ebcf6d pop esi
00ebcf6e leave
00ebcf6f ret
```

## Acceptance
The per-RVA result in [acceptance-t308.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t308.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-308` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
