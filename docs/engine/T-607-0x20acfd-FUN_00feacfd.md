# FUN_00feacfd (0x20acfd)

- Ticket: T-607
- RVA: `0x20acfd` / VA: `0xfeacfd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 103 bytes, decoded 103 bytes, 23 instructions
- Body SHA256: `3aa370cf93a311cccf719368e5bf9cddba8b202b38cde69bb9290b7e22999819`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x20acfd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x20acfd.txt`

<!-- procedure-contracts: 0x20acfd -->

## Observed static contract
- Direct callees observed: 0x229d5 (FUN_00e029d5), 0x178c0 (operator=), 0x31698b (FUN_010f698b), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (1 total): 0x1205fe (unnamed)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: mov:8, push:4, call:4, lea:3, pop:3, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe029d5, 0xdf78c0, 0x11bc098, 0x10f698b, 0x11bc084, 0x11bbea0, 0x11bbebc, 0x110d6a8

## Supported behavioral claims
A 23-instruction body over 103 retained bytes with 1 observed direct caller. Mnemonic profile: mov:8, push:4, call:4, lea:3, pop:3, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x229d5 (FUN_00e029d5), 0x178c0 (operator=), 0x31698b (FUN_010f698b), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x1205fe (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x20acfd; no runtime behavior is claimed.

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
00feacfd push esi
00feacfe mov esi ecx
00fead00 lea ecx [esi + 0x50]
00fead03 call 0xe029d5
00fead08 lea eax [esi + 4]
00fead0b mov byte ptr [esi + 0x34] 0
00fead0f push eax
00fead10 lea ecx [esi + 0x38]
00fead13 call 0xdf78c0
00fead18 mov ecx 0x11bc098
00fead1d call 0x10f698b
00fead22 push 0x11bc084
00fead27 push 0xb642054
00fead2c mov dword ptr [0xb642060] 0x11bbea0
00fead36 mov dword ptr [0xb642058] 0x11bbebc
00fead40 mov dword ptr [0xb64205c] 0x420
00fead4a mov dword ptr [0xb642064] 3
00fead54 mov byte ptr [0xb642069] 1
00fead5b call 0x110d6a8
00fead60 pop ecx
00fead61 pop ecx
00fead62 pop esi
00fead63 ret
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
