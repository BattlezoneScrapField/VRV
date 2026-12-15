# FUN_00ed36fa (0xf36fa)

- Ticket: T-335
- RVA: `0xf36fa` / VA: `0xed36fa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 41 bytes, decoded 41 bytes, 19 instructions
- Body SHA256: `9cae63d519393b0b9d78db2397a14e7043cb8489939195f9dbfccbc9f9b64600`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xf36fa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf36fa.txt`

<!-- procedure-contracts: 0xf36fa -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (11 total): 0xd3be6 (ResumeAudio), 0xd3bff (PauseAudio), 0xed681 (FUN_00ecd636), 0xedc63 (FUN_00ecdc21), 0xedcc1 (FUN_00ecdc8a), 0xef571 (FUN_00ecf571), 0xf383b (FUN_00ed382e), 0xf3973 (FUN_00ed3973)
- Branch census: `{"jumps_conditional": 4, "returns": 2}`
- Mnemonic profile: je:3, mov:3, test:2, xor:2, cmp:2, pop:2, ret:2, push:1, inc:1, jb:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xed371b, 0xed371b, 0xed371f, 0xed370b

## Supported behavioral claims
This body a 19-instruction body over 41 retained bytes with 11 observed direct callers. Mnemonic profile: je:3, mov:3, test:2, xor:2, cmp:2, pop:2, ret:2, push:1. Branch census: {"jumps_conditional": 4, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0xd3be6 (ResumeAudio), 0xd3bff (PauseAudio), 0xed681 (FUN_00ecd636), 0xedc63 (FUN_00ecdc21), 0xedcc1 (FUN_00ecdc8a), 0xef571 (FUN_00ecf571). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf36fa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00ed36fa push esi
00ed36fb test ecx ecx
00ed36fd je 0xed371b
00ed36ff mov edx dword ptr [0x126ac74]
00ed3705 xor eax eax
00ed3707 test edx edx
00ed3709 je 0xed371b
00ed370b mov esi dword ptr [eax*4 + 0x126ac90]
00ed3712 cmp dword ptr [esi] ecx
00ed3714 je 0xed371f
00ed3716 inc eax
00ed3717 cmp eax edx
00ed3719 jb 0xed370b
00ed371b xor eax eax
00ed371d pop esi
00ed371e ret
00ed371f mov eax esi
00ed3721 pop esi
00ed3722 ret
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
