# FUN_00e9b8fc (0xbb8fc)

- Ticket: T-315
- RVA: `0xbb8fc` / VA: `0xe9b8fc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 23 instructions
- Body SHA256: `e8b520cd33895494fcde29eebd5aabcedd92bf078b99c2970e325e78faef3f85`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-315-0xbb8fc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbb8fc.txt`

<!-- procedure-contracts: 0xbb8fc -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xbb8e8 (FUN_00e9b8e8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xe9b92c, 0xe5458d, 0xe9b8e8, 0xe9b92e

## Supported behavioral claims
This body a 23-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xbb8e8 (FUN_00e9b8e8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbb8fc; no runtime behavior is claimed.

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
00e9b8fc push ebp
00e9b8fd mov ebp esp
00e9b8ff push ecx
00e9b900 push esi
00e9b901 push 0x60
00e9b903 mov ecx 0x14a88a0
00e9b908 call 0x110c613
00e9b90d mov esi eax
00e9b90f mov dword ptr [ebp - 4] esi
00e9b912 test esi esi
00e9b914 je 0xe9b92c
00e9b916 push 0x60
00e9b918 push 0
00e9b91a push esi
00e9b91b call 0xe5458d
00e9b920 add esp 0xc
00e9b923 mov ecx esi
00e9b925 call 0xe9b8e8
00e9b92a jmp 0xe9b92e
00e9b92c xor eax eax
00e9b92e pop esi
00e9b92f leave
00e9b930 ret
```

## Acceptance
The per-RVA result in [acceptance-t315.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t315.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-315` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
