# FUN_00e18bbc (0x38bbc)

- Ticket: T-547
- RVA: `0x38bbc` / VA: `0xe18bbc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 48 bytes, decoded 48 bytes, 14 instructions
- Body SHA256: `31927db458a076accd23ae661fe20e577e9c85e4befdf35ac0bb2cfe5afd46d9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-547-0x38bbc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x38bbc.txt`

<!-- procedure-contracts: 0x38bbc -->

## Observed static contract
- Direct callees observed: 0x15c18 (FUN_00df5c18)
- Direct callers observed (3 total): 0x38244 (unnamed), 0x38cba (FUN_00e18cb0), 0x21d7b2 (FUN_00ffd130)
- Branch census: `{"calls_direct": 1, "jumps_indirect": 1}`
- Mnemonic profile: mov:7, lea:3, push:1, call:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11be1b4, 0xdf5c18, 0x11332e8

## Supported behavioral claims
A 14-instruction body over 48 retained bytes with 3 observed direct callers. Mnemonic profile: mov:7, lea:3, push:1, call:1, pop:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_indirect": 1}. Resolved callees (sample): 0x15c18 (FUN_00df5c18). Direct callers (sample): 0x38244 (unnamed), 0x38cba (FUN_00e18cb0), 0x21d7b2 (FUN_00ffd130). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x38bbc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00e18bbc push esi
00e18bbd mov esi ecx
00e18bbf mov eax dword ptr [esi - 0x60]
00e18bc2 lea ecx [esi - 0x50]
00e18bc5 mov eax dword ptr [eax + 4]
00e18bc8 mov dword ptr [eax + esi - 0x60] 0x11be1b4
00e18bd0 mov eax dword ptr [esi - 0x60]
00e18bd3 mov edx dword ptr [eax + 4]
00e18bd6 lea eax [edx - 0x60]
00e18bd9 mov dword ptr [edx + esi - 0x64] eax
00e18bdd call 0xdf5c18
00e18be2 lea ecx [esi - 0x48]
00e18be5 pop esi
00e18be6 jmp dword ptr [0x11332e8]
```

## Acceptance
The per-RVA result in [acceptance-t547.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t547.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-547` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
