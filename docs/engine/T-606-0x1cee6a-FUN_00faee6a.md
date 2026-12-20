# FUN_00faee6a (0x1cee6a)

- Ticket: T-606
- RVA: `0x1cee6a` / VA: `0xfaee6a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 2411 bytes, decoded 2411 bytes, 758 instructions
- Body SHA256: `eef428dfb49eb918a0e9d3553806ebda8793356eb75a56c00a6a610fe8442e2a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1cee6a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cee6a.txt`

<!-- procedure-contracts: 0x1cee6a -->

## Observed static contract
- Direct callees observed: 0x3334d4 (FUN_011134d4), 0x333594 (FUN_01113594), 0x333594 (FUN_01113594), 0x333594 (FUN_01113594), 0x333594 (FUN_01113594), 0x333594 (FUN_01113594), 0x333594 (FUN_01113594), 0x333594 (FUN_01113594)
- Direct callers observed (1 total): 0x1d591b (FUN_00fb58b6)
- Branch census: `{"calls_direct": 143, "jumps_conditional": 16, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: push:340, call:143, mov:119, lea:28, add:26, xor:19, inc:19, cmp:16, pop:8, je:6, jl:6, or:5
- SSE/FPU mnemonics: none
- Stack memory operands: 28
- Image immediates referenced: 0x123c034, 0xfa75e1, 0x11aec0c, 0x11134d4, 0x11aec14, 0x1113594, 0x11aec24, 0x1113594

## Supported behavioral claims
A 758-instruction body over 2411 retained bytes with 1 observed direct caller. Mnemonic profile: push:340, call:143, mov:119, lea:28, add:26, xor:19, inc:19, cmp:16, pop:8, je:6, jl:6, or:5. Branch census: {"calls_direct": 143, "jumps_conditional": 16, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x3334d4 (FUN_011134d4), 0x333594 (FUN_01113594), 0x333594 (FUN_01113594), 0x333594 (FUN_01113594), 0x333594 (FUN_01113594), 0x333594 (FUN_01113594). Direct callers (sample): 0x1d591b (FUN_00fb58b6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cee6a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 758 instructions)
```asm
00faee6a push ebp
00faee6b mov ebp esp
00faee6d sub esp 0x104
00faee73 mov eax dword ptr [0x123c034]
00faee78 xor eax ebp
00faee7a mov dword ptr [ebp - 4] eax
00faee7d push ebx
00faee7e push esi
00faee7f push edi
00faee80 xor ebx ebx
00faee82 xor eax eax
00faee84 push ebx
00faee85 mov esi 0xfa75e1
00faee8a inc eax
00faee8b push esi
00faee8c push 0x11aec0c
00faee91 mov byte ptr [0x129a58f] al
00faee96 call 0x11134d4
00faee9b push ebx
00faee9c push 0x11aec14
00faeea1 call 0x1113594
00faeea6 push ebx
00faeea7 push 0x11aec24
00faeeac call 0x1113594
00faeeb1 push ebx
00faeeb2 push 0x11aec34
00faeeb7 call 0x1113594
00faeebc push ebx
00faeebd push 0x11aec44
00faeec2 call 0x1113594
00faeec7 push ebx
00faeec8 push 0x11aec5c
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
