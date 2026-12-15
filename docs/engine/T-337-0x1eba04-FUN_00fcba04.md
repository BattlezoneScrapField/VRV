# FUN_00fcba04 (0x1eba04)

- Ticket: T-337
- RVA: `0x1eba04` / VA: `0xfcba04`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 145 bytes, decoded 145 bytes, 56 instructions
- Body SHA256: `a28de3295a1c30488204aefc4b6171c9d73a39e60f069802df8c0b0841022ff0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1eba04.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eba04.txt`

<!-- procedure-contracts: 0x1eba04 -->

## Observed static contract
- Direct callees observed: 0x1d6d91 (FUN_00fb6d91), 0xda9c (FUN_00deda9c), 0x318707 (FUN_010f8707), 0x1eb65c (FUN_00fcb65c), 0x318707 (FUN_010f8707)
- Direct callers observed (12 total): 0xd4774 (AddToMessagesBox2), 0xd5436 (FlagScore), 0xd5524 (FlagRecover), 0xd5603 (FlagSteal), 0xd5fa4 (AddToMessagesBox), 0x197271 (FUN_00f77183), 0x1ab7f5 (FUN_00f8b6be), 0x1ab94c (FUN_00f8b860)
- Branch census: `{"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 7, "returns": 1}`
- Mnemonic profile: push:16, mov:9, call:6, test:5, je:4, pop:4, jne:3, cmp:3, lea:1, inc:1, sub:1, cmovg:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfcba11, 0xfb6d91, 0xfcba3c, 0x11b6064, 0xdeda9c, 0xfcba7a, 0xfcba5f, 0xfcba75

## Supported behavioral claims
This body a 56-instruction body over 145 retained bytes with 12 observed direct callers. Mnemonic profile: push:16, mov:9, call:6, test:5, je:4, pop:4, jne:3, cmp:3. Branch census: {"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 7, "returns": 1}. Resolved callees (sample): 0x1d6d91 (FUN_00fb6d91), 0xda9c (FUN_00deda9c), 0x318707 (FUN_010f8707), 0x1eb65c (FUN_00fcb65c), 0x318707 (FUN_010f8707). Direct callers (sample): 0xd4774 (AddToMessagesBox2), 0xd5436 (FlagScore), 0xd5524 (FlagRecover), 0xd5603 (FlagSteal), 0xd5fa4 (AddToMessagesBox), 0x197271 (FUN_00f77183). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eba04; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 56 instructions)
```asm
00fcba04 push ebp
00fcba05 mov ebp esp
00fcba07 push ecx
00fcba08 push esi
00fcba09 push edi
00fcba0a mov edi ecx
00fcba0c mov esi edi
00fcba0e lea ecx [esi + 1]
00fcba11 mov al byte ptr [esi]
00fcba13 inc esi
00fcba14 test al al
00fcba16 jne 0xfcba11
00fcba18 sub esi ecx
00fcba1a mov eax 0x3e8
00fcba1f cmp esi eax
00fcba21 cmovg esi eax
00fcba24 call 0xfb6d91
00fcba29 test eax eax
00fcba2b je 0xfcba3c
00fcba2d push edi
00fcba2e push 0x11b6064
00fcba33 push eax
00fcba34 call 0xdeda9c
00fcba39 add esp 0xc
00fcba3c cmp byte ptr [0x12a2390] 0
00fcba43 jne 0xfcba7a
00fcba45 cmp dword ptr [0x12a2370] 0
00fcba4c jne 0xfcba5f
00fcba4e mov ecx dword ptr [0x12a2384]
00fcba54 test ecx ecx
00fcba56 je 0xfcba75
00fcba58 mov eax dword ptr [ecx]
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
