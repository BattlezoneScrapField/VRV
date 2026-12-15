# FUN_00facbfd (0x1ccbfd)

- Ticket: T-329
- RVA: `0x1ccbfd` / VA: `0xfacbfd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 107 bytes, decoded 107 bytes, 35 instructions
- Body SHA256: `b16032c066981446c40c1ccc20067282172d8530864edd20757f2dc6d21cc39e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x1ccbfd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ccbfd.txt`

<!-- procedure-contracts: 0x1ccbfd -->

## Observed static contract
- Direct callees observed: 0x182705 (FUN_00f62705)
- Direct callers observed (10 total): 0x1ca451 (FUN_00faa27e), 0x1cb243 (FUN_00fab230), 0x1cb396 (FUN_00fab37f), 0x1cb5d5 (FUN_00fab59f), 0x1cb834 (FUN_00fab7d3), 0x1cba99 (FUN_00fab7d3), 0x1cc478 (FUN_00fac29f), 0x1cc8d7 (FUN_00fac8ab)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:8, push:4, pop:4, add:3, cmp:2, inc:2, or:1, rep stosd:1, xor:1, test:1, jle:1, movzx:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfacc66, 0xf62705, 0xfacc59, 0x117a060, 0xfacc2e

## Supported behavioral claims
This body a 35-instruction body over 107 retained bytes with 10 observed direct callers. Mnemonic profile: mov:8, push:4, pop:4, add:3, cmp:2, inc:2, or:1, rep stosd:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x182705 (FUN_00f62705). Direct callers (sample): 0x1ca451 (FUN_00faa27e), 0x1cb243 (FUN_00fab230), 0x1cb396 (FUN_00fab37f), 0x1cb5d5 (FUN_00fab59f), 0x1cb834 (FUN_00fab7d3), 0x1cba99 (FUN_00fab7d3). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ccbfd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00facbfd push edi
00facbfe push 0x20
00facc00 or eax 0xffffffff
00facc03 mov edi 0x129a590
00facc08 pop ecx
00facc09 rep stosd dword ptr es:[edi] eax
00facc0b mov edi dword ptr [0x129aa58]
00facc11 xor edx edx
00facc13 mov dword ptr [0x129a584] edx
00facc19 mov dword ptr [0x129a588] edx
00facc1f test edi edi
00facc21 jle 0xfacc66
00facc23 push ebx
00facc24 push esi
00facc25 mov esi dword ptr [0x129aa54]
00facc2b add esi 0x12
00facc2e movzx ebx byte ptr [esi]
00facc31 mov ecx ebx
00facc33 call 0xf62705
00facc38 cmp eax 1
00facc3b ja 0xfacc59
00facc3d mov ecx eax
00facc3f shl eax 4
00facc42 sub eax dword ptr [ecx*4 + 0x117a060]
00facc49 add eax ebx
00facc4b inc dword ptr [ecx*4 + 0x129a584]
00facc52 mov dword ptr [eax*4 + 0x129a590] edx
00facc59 inc edx
00facc5a add esi 0xf70
00facc60 cmp edx edi
00facc62 jl 0xfacc2e
00facc64 pop esi
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
