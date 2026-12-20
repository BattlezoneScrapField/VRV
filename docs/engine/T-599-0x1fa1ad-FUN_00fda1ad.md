# FUN_00fda1ad (0x1fa1ad)

- Ticket: T-599
- RVA: `0x1fa1ad` / VA: `0xfda1ad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 45 bytes, decoded 45 bytes, 15 instructions
- Body SHA256: `c6b6f98aab2001348f17551b9e2dc7468f6c5043caea15719470ce56a3f1fd99`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-599-0x1fa1ad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fa1ad.txt`

<!-- procedure-contracts: 0x1fa1ad -->

## Observed static contract
- Direct callees observed: 0x201898 (FUN_00fe1898)
- Direct callers observed (1 total): 0x572f (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:5, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11b8248, 0xfe1898, 0x11b825c

## Supported behavioral claims
A 15-instruction body over 45 retained bytes with 1 observed direct caller. Mnemonic profile: push:6, mov:5, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x201898 (FUN_00fe1898). Direct callers (sample): 0x572f (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fa1ad; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00fda1ad push ebp
00fda1ae mov ebp esp
00fda1b0 push ecx
00fda1b1 push esi
00fda1b2 push ecx
00fda1b3 push 0x11b8248
00fda1b8 mov esi 0x16b22e0
00fda1bd push 0x49524546
00fda1c2 mov ecx esi
00fda1c4 call 0xfe1898
00fda1c9 mov eax esi
00fda1cb mov dword ptr [0x16b22e0] 0x11b825c
00fda1d5 pop esi
00fda1d6 leave
00fda1d7 ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t599.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t599.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-599` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
