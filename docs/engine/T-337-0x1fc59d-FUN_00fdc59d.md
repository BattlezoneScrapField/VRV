# FUN_00fdc59d (0x1fc59d)

- Ticket: T-337
- RVA: `0x1fc59d` / VA: `0xfdc59d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 62 bytes, decoded 62 bytes, 17 instructions
- Body SHA256: `3c74fb6aa49d6b2dc68bad05998a92186d9e877a418058a465bbea3e0a55a808`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1fc59d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fc59d.txt`

<!-- procedure-contracts: 0x1fc59d -->

## Observed static contract
- Direct callees observed: 0x1f70a4 (FUN_00fd70a4)
- Direct callers observed (1 total): 0x5778 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:6, call:1, and:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11b8818, 0xfd70a4, 0x11b8828

## Supported behavioral claims
This body a 17-instruction body over 62 retained bytes with 1 observed direct callers. Mnemonic profile: push:6, mov:6, call:1, and:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x1f70a4 (FUN_00fd70a4). Direct callers (sample): 0x5778 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fc59d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00fdc59d push ebp
00fdc59e mov ebp esp
00fdc5a0 push ecx
00fdc5a1 push esi
00fdc5a2 push ecx
00fdc5a3 push 0x11b8818
00fdc5a8 mov esi 0x16b3a50
00fdc5ad push 0x4d47554e
00fdc5b2 mov ecx esi
00fdc5b4 call 0xfd70a4
00fdc5b9 and dword ptr [0x16b41dc] 0
00fdc5c0 mov eax esi
00fdc5c2 mov dword ptr [0x16b3a50] 0x11b8828
00fdc5cc mov dword ptr [0x16b4180] 0x3e4ccccd
00fdc5d6 pop esi
00fdc5d7 leave
00fdc5d8 ret 0xc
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
