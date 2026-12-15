# FUN_00e51cdd (0x71cdd)

- Ticket: T-321
- RVA: `0x71cdd` / VA: `0xe51cdd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 125 bytes, decoded 125 bytes, 33 instructions
- Body SHA256: `6c16e79feae73dda9b9f6719d7fccc41bdeaf4c6a23a8ba06861f4bef00d1510`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-321-0x71cdd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x71cdd.txt`

<!-- procedure-contracts: 0x71cdd -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x71cb0 (FUN_00e51cb0), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x7175d (FUN_00e511e1)
- Branch census: `{"calls_direct": 3, "calls_indirect": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:16, call:5, push:4, lea:3, and:2, cmp:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0x111c055, 0xe539f5, 0xe51d19, 0x113791c, 0x1137924, 0x11333ac, 0x11333c4, 0x1137918

## Supported behavioral claims
This body a 33-instruction body over 125 retained bytes with 1 observed direct callers. Mnemonic profile: mov:16, call:5, push:4, lea:3, and:2, cmp:1, je:1, ret:1. Branch census: {"calls_direct": 3, "calls_indirect": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x71cb0 (FUN_00e51cb0), 0x739be (__EH_epilog3). Direct callers (sample): 0x7175d (FUN_00e511e1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x71cdd; no runtime behavior is claimed.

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
00e51cdd push 8
00e51cdf mov eax 0x111c055
00e51ce4 call 0xe539f5
00e51ce9 mov edi ecx
00e51ceb mov dword ptr [ebp - 0x14] edi
00e51cee and dword ptr [ebp - 0x10] 0
00e51cf2 cmp dword ptr [ebp + 0xc] 0
00e51cf6 je 0xe51d19
00e51cf8 lea ecx [edi + 0x68]
00e51cfb mov dword ptr [edi] 0x113791c
00e51d01 mov dword ptr [edi + 0x10] 0x1137924
00e51d08 call dword ptr [0x11333ac]
00e51d0e and dword ptr [ebp - 4] 0
00e51d12 mov dword ptr [ebp - 0x10] 1
00e51d19 push 0
00e51d1b lea esi [edi + 0x18]
00e51d1e mov ecx edi
00e51d20 push esi
00e51d21 call dword ptr [0x11333c4]
00e51d27 mov eax dword ptr [edi]
00e51d29 mov ecx esi
00e51d2b push dword ptr [ebp + 8]
00e51d2e mov dword ptr [ebp - 4] 1
00e51d35 mov eax dword ptr [eax + 4]
00e51d38 mov dword ptr [edi + eax] 0x1137918
00e51d3f mov eax dword ptr [edi]
00e51d41 mov edx dword ptr [eax + 4]
00e51d44 lea eax [edx - 0x68]
00e51d47 mov dword ptr [edx + edi - 4] eax
00e51d4b call 0xe51cb0
00e51d50 mov eax edi
00e51d52 call 0xe539be
```

## Acceptance
The per-RVA result in [acceptance-t321.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t321.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-321` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
