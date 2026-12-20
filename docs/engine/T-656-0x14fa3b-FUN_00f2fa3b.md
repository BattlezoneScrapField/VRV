# FUN_00f2fa3b (0x14fa3b)

- Ticket: T-656
- RVA: `0x14fa3b` / VA: `0xf2fa3b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 21 instructions
- Body SHA256: `6fa8429d36947bb0dee41a4e519d1e25c60485612099404731cb6303bdae5db6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-656-0x14fa3b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14fa3b.txt`

<!-- procedure-contracts: 0x14fa3b -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x15337a (FUN_00f332cd)
- Branch census: `{"jumps_conditional": 3, "returns": 2}`
- Mnemonic profile: movss:4, ucomiss:3, lahf:3, test:3, jp:3, mov:2, ret:2, xor:1
- SSE/FPU mnemonics: movss, ucomiss
- Stack memory operands: 0
- Image immediates referenced: 0xf2fa83, 0xf2fa83, 0xf2fa83

## Supported behavioral claims
A 21-instruction body over 75 retained bytes with 1 observed direct caller. Mnemonic profile: movss:4, ucomiss:3, lahf:3, test:3, jp:3, mov:2, ret:2, xor:1. Branch census: {"jumps_conditional": 3, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0x15337a (FUN_00f332cd). SSE/FPU mnemonics: movss, ucomiss. These are static observations from the retained linear decode of 0x14fa3b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00f2fa3b mov edx dword ptr [ecx + 0x478]
00f2fa41 movss xmm0 dword ptr [ecx + 0x560]
00f2fa49 movss xmm1 dword ptr [edx + 0x684]
00f2fa51 ucomiss xmm0 xmm1
00f2fa54 lahf
00f2fa55 test ah 0x44
00f2fa58 jp 0xf2fa83
00f2fa5a movss xmm0 dword ptr [ecx + 0x564]
00f2fa62 ucomiss xmm0 xmm1
00f2fa65 lahf
00f2fa66 test ah 0x44
00f2fa69 jp 0xf2fa83
00f2fa6b movss xmm0 dword ptr [ecx + 0x568]
00f2fa73 ucomiss xmm0 dword ptr [edx + 0x688]
00f2fa7a lahf
00f2fa7b test ah 0x44
00f2fa7e jp 0xf2fa83
00f2fa80 mov al 1
00f2fa82 ret
00f2fa83 xor al al
00f2fa85 ret
```

## Acceptance
The per-RVA result in [acceptance-t656.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t656.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-656` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
