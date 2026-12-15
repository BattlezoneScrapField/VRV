# FUN_00efcef6 (0x11cef6)

- Ticket: T-275
- RVA: `0x11cef6` / VA: `0xefcef6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 497 bytes, decoded 497 bytes, 134 instructions
- Body SHA256: `9e0ccd28c9784bc5803fd2bb2b43992d7d27665a9cf98e4dd5908750dc4ebbcb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-275-0x11cef6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11cef6.txt`

<!-- procedure-contracts: 0x11cef6 -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x333a35 (FUN_01113a35), 0xaf2c (FUN_00deaf2c), 0x32f453 (FUN_0110f453), 0x21db72 (FUN_00ffdb72), 0x21db72 (FUN_00ffdb72), 0x21db72 (FUN_00ffdb72), 0x21db72 (FUN_00ffdb72)
- Direct callers observed (1 total): 0x11bf90 (unnamed)
- Branch census: `{"calls_direct": 24, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:45, push:37, call:25, add:6, lea:5, pop:4, je:3, test:2, or:2, jmp:2, cmp:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 18
- Image immediates referenced: 0x111fe21, 0xe53a29, 0x1248420, 0x1113a35, 0xefd054, 0xefd054, 0x11336f4, 0x1185ba4

## Supported behavioral claims
This body a 134-instruction body over 497 retained bytes with 1 observed direct callers. Mnemonic profile: mov:45, push:37, call:25, add:6, lea:5, pop:4, je:3, test:2. Branch census: {"calls_direct": 24, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x333a35 (FUN_01113a35), 0xaf2c (FUN_00deaf2c), 0x32f453 (FUN_0110f453), 0x21db72 (FUN_00ffdb72), 0x21db72 (FUN_00ffdb72). Direct callers (sample): 0x11bf90 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11cef6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 134 instructions)
```asm
00efcef6 push 0x424
00efcefb mov eax 0x111fe21
00efcf00 call 0xe53a29
00efcf05 mov ecx 0x1248420
00efcf0a call 0x1113a35
00efcf0f test eax eax
00efcf11 je 0xefd054
00efcf17 cmp byte ptr [eax] 0
00efcf1a je 0xefd054
00efcf20 push -1
00efcf22 push eax
00efcf23 push 0x104
00efcf28 lea eax [ebp - 0x218]
00efcf2e push eax
00efcf2f lea eax [ebp - 0x424]
00efcf35 push eax
00efcf36 call dword ptr [0x11336f4]
00efcf3c add esp 0x14
00efcf3f lea eax [ebp - 0x218]
00efcf45 push eax
00efcf46 push 0x12629e0
00efcf4b lea eax [ebp - 0x420]
00efcf51 push 0x1185ba4
00efcf56 push eax
00efcf57 call 0xdeaf2c
00efcf5c lea eax [ebp - 0x420]
00efcf62 push eax
00efcf63 call 0x110f453
00efcf68 add esp 0x14
00efcf6b test al al
00efcf6d je 0xefd047
00efcf73 mov esi 0x1193328
```

## Acceptance
The per-RVA result in [acceptance-t275.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t275.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-275` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
