# FUN_00efbd0f (0x11bd0f)

- Ticket: T-507
- RVA: `0x11bd0f` / VA: `0xefbd0f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 133 bytes, decoded 133 bytes, 33 instructions
- Body SHA256: `6d4182f9e0b4d8235bb6dd567b9ed8c16a42c838dec8bb1c00d06118f927f190`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-507-0x11bd0f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11bd0f.txt`

<!-- procedure-contracts: 0x11bd0f -->

## Observed static contract
- Direct callees observed: 0x1954ce (FUN_00f754ce), 0x2debe0 (FUN_010bebe0), 0x14efad (FUN_00f2efad), 0x1d4483 (FUN_00fb4483), 0x1db579 (FUN_00fbb579)
- Direct callers observed (1 total): 0x11a0b9 (unnamed)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:11, call:5, push:2, movss:2, je:2, sub:1, inc:1, lea:1, test:1, cmp:1, jmp:1, dec:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 1
- Image immediates referenced: 0xf754ce, 0x10bebe0, 0xf2efad, 0xfb4483, 0xefbd71, 0x123d730, 0xefbd71, 0xfbb579

## Supported behavioral claims
A 33-instruction body over 133 retained bytes with 1 observed direct caller. Mnemonic profile: mov:11, call:5, push:2, movss:2, je:2, sub:1, inc:1, lea:1, test:1, cmp:1, jmp:1, dec:1. Branch census: {"calls_direct": 5, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1954ce (FUN_00f754ce), 0x2debe0 (FUN_010bebe0), 0x14efad (FUN_00f2efad), 0x1d4483 (FUN_00fb4483), 0x1db579 (FUN_00fbb579). Direct callers (sample): 0x11a0b9 (unnamed). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x11bd0f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 33 instructions)
```asm
00efbd0f push ebp
00efbd10 mov ebp esp
00efbd12 mov eax dword ptr [0x12a8e18]
00efbd17 sub esp 0x2c
00efbd1a inc dword ptr [eax + 0x68]
00efbd1d mov eax dword ptr [0x12a8e18]
00efbd22 push ebx
00efbd23 mov bl 1
00efbd25 movss xmm0 dword ptr [eax + 0xcc]
00efbd2d call 0xf754ce
00efbd32 mov eax dword ptr [0x12a8e18]
00efbd37 lea ecx [ebp - 0x2c]
00efbd3a movss xmm1 dword ptr [eax + 0xcc]
00efbd42 call 0x10bebe0
00efbd47 call 0xf2efad
00efbd4c call 0xfb4483
00efbd51 test al al
00efbd53 je 0xefbd71
00efbd55 mov eax dword ptr [0x123d730]
00efbd5a cmp dword ptr [eax*4 + 0xb65b730] 0xb
00efbd62 je 0xefbd71
00efbd64 mov ecx dword ptr [0x12a1a50]
00efbd6a call 0xfbb579
00efbd6f jmp 0xefbd8f
00efbd71 mov eax dword ptr [0x12a8e18]
00efbd76 mov dword ptr [0x126c9a0] 0x3f800000
00efbd80 mov dword ptr [0x126c8dc] 0x3f800000
00efbd8a dec dword ptr [eax + 0x68]
00efbd8d xor bl bl
00efbd8f mov al bl
00efbd91 pop ebx
00efbd92 leave
```

## Acceptance
The per-RVA result in [acceptance-t507.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t507.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-507` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
