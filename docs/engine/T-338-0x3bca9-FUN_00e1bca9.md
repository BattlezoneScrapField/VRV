# FUN_00e1bca9 (0x3bca9)

- Ticket: T-338
- RVA: `0x3bca9` / VA: `0xe1bca9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `fb16f4db448455bdd4c74ab8952195108fbf6894276ee3e0e9674add4f2292b4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x3bca9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3bca9.txt`

<!-- procedure-contracts: 0x3bca9 -->

## Observed static contract
- Direct callees observed: 0x22e995 (FUN_0100e995), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x100e995, 0xe1bcda, 0xe1bccd, 0x110c88b, 0xe1bcda, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x22e995 (FUN_0100e995), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3bca9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00e1bca9 push ebp
00e1bcaa mov ebp esp
00e1bcac push esi
00e1bcad mov esi ecx
00e1bcaf call 0x100e995
00e1bcb4 test byte ptr [ebp + 8] 1
00e1bcb8 je 0xe1bcda
00e1bcba test byte ptr [ebp + 8] 4
00e1bcbe jne 0xe1bccd
00e1bcc0 push esi
00e1bcc1 mov ecx 0x1860d50
00e1bcc6 call 0x110c88b
00e1bccb jmp 0xe1bcda
00e1bccd push 0x170
00e1bcd2 push esi
00e1bcd3 call 0xdeabb0
00e1bcd8 pop ecx
00e1bcd9 pop ecx
00e1bcda mov eax esi
00e1bcdc pop esi
00e1bcdd pop ebp
00e1bcde ret 4
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
