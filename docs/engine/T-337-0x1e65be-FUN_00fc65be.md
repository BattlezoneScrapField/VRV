# FUN_00fc65be (0x1e65be)

- Ticket: T-337
- RVA: `0x1e65be` / VA: `0xfc65be`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 254 bytes, decoded 254 bytes, 86 instructions
- Body SHA256: `af78a269a33c0cc10706b56b398164c8b77483b4944995db0b18c36532c5b36f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1e65be.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e65be.txt`

<!-- procedure-contracts: 0x1e65be -->

## Observed static contract
- Direct callees observed: 0x21f83f (FUN_00fff83f), 0x21f83f (FUN_00fff83f), 0x2d922 (FUN_00e0d922)
- Direct callers observed (1 total): 0x1e7728 (FUN_00fc7704)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 13, "jumps_direct": 6, "returns": 1}`
- Mnemonic profile: mov:34, je:10, sub:8, push:7, test:6, jmp:6, pop:5, call:3, sar:2, jne:2, cmp:1, jb:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfc66b8, 0xfff83f, 0xfff83f, 0xfc6693, 0xfc667b, 0xfc6663, 0xfc664b, 0xfc6633

## Supported behavioral claims
This body a 86-instruction body over 254 retained bytes with 1 observed direct callers. Mnemonic profile: mov:34, je:10, sub:8, push:7, test:6, jmp:6, pop:5, call:3. Branch census: {"calls_direct": 3, "jumps_conditional": 13, "jumps_direct": 6, "returns": 1}. Resolved callees (sample): 0x21f83f (FUN_00fff83f), 0x21f83f (FUN_00fff83f), 0x2d922 (FUN_00e0d922). Direct callers (sample): 0x1e7728 (FUN_00fc7704). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e65be; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 86 instructions)
```asm
00fc65be push ecx
00fc65bf push esi
00fc65c0 mov esi ecx
00fc65c2 push edi
00fc65c3 mov eax dword ptr [esi + 0x1c]
00fc65c6 sub eax dword ptr [esi + 0x18]
00fc65c9 sar eax 2
00fc65cc cmp eax 2
00fc65cf jb 0xfc66b8
00fc65d5 mov ecx dword ptr [0x12a2ec0]
00fc65db call 0xfff83f
00fc65e0 mov ecx dword ptr [0x12a2ec0]
00fc65e6 mov edi dword ptr [eax + 0x7c]
00fc65e9 call 0xfff83f
00fc65ee mov al byte ptr [eax + 0x80]
00fc65f4 sub edi 0
00fc65f7 je 0xfc6693
00fc65fd sub edi 1
00fc6600 je 0xfc667b
00fc6602 sub edi 1
00fc6605 je 0xfc6663
00fc6607 sub edi 1
00fc660a je 0xfc664b
00fc660c sub edi 1
00fc660f je 0xfc6633
00fc6611 sub edi 1
00fc6614 jne 0xfc66b8
00fc661a mov edx dword ptr [esi + 0x1c]
00fc661d test al al
00fc661f mov ecx dword ptr [esi + 0x18]
00fc6622 mov eax edx
00fc6624 mov esi 0xfc66e1
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
