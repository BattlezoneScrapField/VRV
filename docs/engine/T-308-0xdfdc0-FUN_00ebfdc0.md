# FUN_00ebfdc0 (0xdfdc0)

- Ticket: T-308
- RVA: `0xdfdc0` / VA: `0xebfdc0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 26 instructions
- Body SHA256: `99b84ee40e02fd2ad5ac1a2c7a15fcabd4d8b2960a24961026e76dcf1abc54b9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-308-0xdfdc0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdfdc0.txt`

<!-- procedure-contracts: 0xdfdc0 -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xdfdac (FUN_00ebfdac)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:8, mov:6, call:3, pop:2, test:1, je:1, add:1, jmp:1, xor:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xebfdf4, 0xe5458d, 0xebfdac, 0xebfdf6

## Supported behavioral claims
This body a 26-instruction body over 58 retained bytes with 0 observed direct callers. Mnemonic profile: push:8, mov:6, call:3, pop:2, test:1, je:1, add:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xdfdac (FUN_00ebfdac). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdfdc0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00ebfdc0 push ebp
00ebfdc1 mov ebp esp
00ebfdc3 push ecx
00ebfdc4 push esi
00ebfdc5 push edi
00ebfdc6 mov edi 0x80
00ebfdcb mov ecx 0x14b3970
00ebfdd0 push edi
00ebfdd1 call 0x110c613
00ebfdd6 mov esi eax
00ebfdd8 mov dword ptr [ebp - 4] esi
00ebfddb test esi esi
00ebfddd je 0xebfdf4
00ebfddf push edi
00ebfde0 push 0
00ebfde2 push esi
00ebfde3 call 0xe5458d
00ebfde8 add esp 0xc
00ebfdeb mov ecx esi
00ebfded call 0xebfdac
00ebfdf2 jmp 0xebfdf6
00ebfdf4 xor eax eax
00ebfdf6 pop edi
00ebfdf7 pop esi
00ebfdf8 leave
00ebfdf9 ret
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
