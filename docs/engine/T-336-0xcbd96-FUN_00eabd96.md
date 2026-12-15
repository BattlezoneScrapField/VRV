# FUN_00eabd96 (0xcbd96)

- Ticket: T-336
- RVA: `0xcbd96` / VA: `0xeabd96`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 45 bytes, decoded 45 bytes, 21 instructions
- Body SHA256: `420c6a379af081b31172a53e8ae1ab6d071b70cd3ac9814fbcc2168448c4269c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xcbd96.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcbd96.txt`

<!-- procedure-contracts: 0xcbd96 -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0xcbdc3 (FUN_00eabdc3)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:5, call:2, pop:2, xor:1, test:1, je:1, rep stosd:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xeabdc1, 0xeabdc3

## Supported behavioral claims
This body a 21-instruction body over 45 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:5, call:2, pop:2, xor:1, test:1, je:1, rep stosd:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0xcbdc3 (FUN_00eabdc3). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcbd96; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00eabd96 push ebp
00eabd97 mov ebp esp
00eabd99 push ecx
00eabd9a push 0x1c
00eabd9c mov ecx 0x14add50
00eabda1 call 0x110c613
00eabda6 mov edx eax
00eabda8 xor eax eax
00eabdaa mov dword ptr [ebp - 4] edx
00eabdad test edx edx
00eabdaf je 0xeabdc1
00eabdb1 push edi
00eabdb2 push 7
00eabdb4 pop ecx
00eabdb5 mov edi edx
00eabdb7 rep stosd dword ptr es:[edi] eax
00eabdb9 mov ecx edx
00eabdbb call 0xeabdc3
00eabdc0 pop edi
00eabdc1 leave
00eabdc2 ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
