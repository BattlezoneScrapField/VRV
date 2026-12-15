# FUN_00edbba6 (0xfbba6)

- Ticket: T-332
- RVA: `0xfbba6` / VA: `0xedbba6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 142 bytes, decoded 142 bytes, 42 instructions
- Body SHA256: `6b838da886c05bedb1f1a68adc855bec4c835e14362c96be2278aeebaa83127d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xfbba6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfbba6.txt`

<!-- procedure-contracts: 0xfbba6 -->

## Observed static contract
- Direct callees observed: 0x70dd8 (FUN_00e50dd8), 0x117a5 (FUN_00df17a5), 0x20b477 (FUN_00feb477), 0x20b58d (FUN_00feb58d), 0x32d435 (FUN_0110d435), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x72baa (FUN_00e529fb)
- Branch census: `{"calls_direct": 6, "calls_indirect": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:15, call:8, mov:6, add:3, xor:2, lea:2, sub:1, test:1, jne:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x123c034, 0xe50c57, 0x123d480, 0xe50dd8, 0xedbc27, 0x1192d68, 0xdf17a5, 0x11870d8

## Supported behavioral claims
This body a 42-instruction body over 142 retained bytes with 1 observed direct callers. Mnemonic profile: push:15, call:8, mov:6, add:3, xor:2, lea:2, sub:1, test:1. Branch census: {"calls_direct": 6, "calls_indirect": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x70dd8 (FUN_00e50dd8), 0x117a5 (FUN_00df17a5), 0x20b477 (FUN_00feb477), 0x20b58d (FUN_00feb58d), 0x32d435 (FUN_0110d435), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x72baa (FUN_00e529fb). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfbba6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 42 instructions)
```asm
00edbba6 push ebp
00edbba7 mov ebp esp
00edbba9 sub esp 0x204
00edbbaf mov eax dword ptr [0x123c034]
00edbbb4 xor eax ebp
00edbbb6 mov dword ptr [ebp - 4] eax
00edbbb9 push esi
00edbbba push 0
00edbbbc push 0xe50c57
00edbbc1 mov esi 0x123d480
00edbbc6 push esi
00edbbc7 call 0xe50dd8
00edbbcc add esp 0xc
00edbbcf test al al
00edbbd1 jne 0xedbc27
00edbbd3 push esi
00edbbd4 lea eax [ebp - 0x204]
00edbbda push 0x1192d68
00edbbdf push eax
00edbbe0 call 0xdf17a5
00edbbe5 add esp 0xc
00edbbe8 push 0x11870d8
00edbbed call 0xfeb477
00edbbf2 mov ecx eax
00edbbf4 call 0xfeb58d
00edbbf9 push 0x2000
00edbbfe push 0x1192e3c
00edbc03 lea eax [ebp - 0x204]
00edbc09 push eax
00edbc0a push dword ptr [0x13dc264]
00edbc10 call 0x110d435
00edbc15 add esp 0x10
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
