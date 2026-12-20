# FUN_00fae0c3 (0x1ce0c3)

- Ticket: T-606
- RVA: `0x1ce0c3` / VA: `0xfae0c3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 128 bytes, decoded 128 bytes, 45 instructions
- Body SHA256: `4c0b9f67a1a54b71efeb21ecf5e9a5e79713e9574e2947b3087af20b28bc540f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1ce0c3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ce0c3.txt`

<!-- procedure-contracts: 0x1ce0c3 -->

## Observed static contract
- Direct callees observed: 0x20b477 (FUN_00feb477), 0x20ab23 (FUN_00feab23), 0x20b477 (FUN_00feb477), 0x20ab8c (FUN_00feab8c), 0x24170 (FUN_00e04170), 0x24170 (FUN_00e04170), 0x24170 (FUN_00e04170), 0x20b477 (FUN_00feb477)
- Direct callers observed (2 total): 0x1c7d11 (unnamed), 0x20a984 (FUN_00fea53b)
- Branch census: `{"calls_direct": 11, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:12, call:11, mov:11, pop:5, test:1, je:1, jmp:1, xor:1, inc:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfeb477, 0xfeab23, 0xfeb477, 0xfeab8c, 0xfae120, 0xe04170, 0xe04170, 0xe04170

## Supported behavioral claims
A 45-instruction body over 128 retained bytes with 2 observed direct callers. Mnemonic profile: push:12, call:11, mov:11, pop:5, test:1, je:1, jmp:1, xor:1, inc:1, ret:1. Branch census: {"calls_direct": 11, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x20b477 (FUN_00feb477), 0x20ab23 (FUN_00feab23), 0x20b477 (FUN_00feb477), 0x20ab8c (FUN_00feab8c), 0x24170 (FUN_00e04170), 0x24170 (FUN_00e04170). Direct callers (sample): 0x1c7d11 (unnamed), 0x20a984 (FUN_00fea53b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ce0c3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 45 instructions)
```asm
00fae0c3 push ebx
00fae0c4 push esi
00fae0c5 push edi
00fae0c6 call 0xfeb477
00fae0cb mov ecx eax
00fae0cd call 0xfeab23
00fae0d2 push eax
00fae0d3 push ecx
00fae0d4 call 0xfeb477
00fae0d9 pop ecx
00fae0da mov ecx eax
00fae0dc call 0xfeab8c
00fae0e1 test al al
00fae0e3 je 0xfae120
00fae0e5 mov ecx 0x57e344d7
00fae0ea call 0xe04170
00fae0ef mov ecx 0xa67172f8
00fae0f4 mov ebx eax
00fae0f6 call 0xe04170
00fae0fb mov ecx 0x8a330bf3
00fae100 mov esi eax
00fae102 call 0xe04170
00fae107 mov edi eax
00fae109 call 0xfeb477
00fae10e push ebx
00fae10f push esi
00fae110 push 0
00fae112 push edi
00fae113 push 0
00fae115 push 3
00fae117 mov ecx eax
00fae119 call 0xfeb083
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
