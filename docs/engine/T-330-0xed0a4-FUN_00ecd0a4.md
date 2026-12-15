# FUN_00ecd0a4 (0xed0a4)

- Ticket: T-330
- RVA: `0xed0a4` / VA: `0xecd0a4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 23 instructions
- Body SHA256: `19026534af7a1878e9e690714aa354a8df66df654b478385e2eb9c0e8dc1586d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xed0a4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xed0a4.txt`

<!-- procedure-contracts: 0xed0a4 -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xed090 (FUN_00ecd090)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xecd0d4, 0xe5458d, 0xecd090, 0xecd0d6

## Supported behavioral claims
This body a 23-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xed090 (FUN_00ecd090). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xed0a4; no runtime behavior is claimed.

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
00ecd0a4 push ebp
00ecd0a5 mov ebp esp
00ecd0a7 push ecx
00ecd0a8 push esi
00ecd0a9 push 0x7c
00ecd0ab mov ecx 0x14b3dd0
00ecd0b0 call 0x110c613
00ecd0b5 mov esi eax
00ecd0b7 mov dword ptr [ebp - 4] esi
00ecd0ba test esi esi
00ecd0bc je 0xecd0d4
00ecd0be push 0x7c
00ecd0c0 push 0
00ecd0c2 push esi
00ecd0c3 call 0xe5458d
00ecd0c8 add esp 0xc
00ecd0cb mov ecx esi
00ecd0cd call 0xecd090
00ecd0d2 jmp 0xecd0d6
00ecd0d4 xor eax eax
00ecd0d6 pop esi
00ecd0d7 leave
00ecd0d8 ret
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
