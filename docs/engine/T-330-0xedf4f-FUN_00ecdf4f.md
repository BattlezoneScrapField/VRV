# FUN_00ecdf4f (0xedf4f)

- Ticket: T-330
- RVA: `0xedf4f` / VA: `0xecdf4f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 119 bytes, decoded 119 bytes, 40 instructions
- Body SHA256: `246fe13861b3704bace13e2cd65081f8694f47014f363e5f1836cbd47bba5386`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xedf4f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xedf4f.txt`

<!-- procedure-contracts: 0xedf4f -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x72e5d (FUN_00e52e5d), 0xb7f0 (FUN_00deb7f0), 0xb4bb (FUN_00deb4bb), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0xf234a (FUN_00ed230a)
- Branch census: `{"calls_direct": 5, "returns": 1}`
- Mnemonic profile: mov:20, push:6, call:5, xor:3, pop:2, lea:1, rep stosd:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x111f76e, 0xe539f5, 0x123d470, 0xe52e5d, 0xdeb7f0, 0xdeb4bb, 0xe539be

## Supported behavioral claims
This body a 40-instruction body over 119 retained bytes with 1 observed direct callers. Mnemonic profile: mov:20, push:6, call:5, xor:3, pop:2, lea:1, rep stosd:1, and:1. Branch census: {"calls_direct": 5, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x72e5d (FUN_00e52e5d), 0xb7f0 (FUN_00deb7f0), 0xb4bb (FUN_00deb4bb), 0x739be (__EH_epilog3). Direct callers (sample): 0xf234a (FUN_00ed230a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xedf4f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
00ecdf4f push 0xc
00ecdf51 mov eax 0x111f76e
00ecdf56 call 0xe539f5
00ecdf5b mov eax dword ptr [0x123d470]
00ecdf60 push 0x20
00ecdf62 mov dword ptr [ebp - 0x10] eax
00ecdf65 call 0xe52e5d
00ecdf6a mov ebx eax
00ecdf6c pop ecx
00ecdf6d mov dword ptr [ebp - 0x14] ebx
00ecdf70 xor edx edx
00ecdf72 lea esi [ebx + 4]
00ecdf75 push 8
00ecdf77 pop ecx
00ecdf78 mov dword ptr [ebp - 4] edx
00ecdf7b xor eax eax
00ecdf7d mov edi ebx
00ecdf7f mov dword ptr [ebp - 0x18] esi
00ecdf82 rep stosd dword ptr es:[edi] eax
00ecdf84 and dword ptr [ebx] eax
00ecdf86 push edx
00ecdf87 push edx
00ecdf88 mov dword ptr [esi] edx
00ecdf8a mov dword ptr [esi + 4] edx
00ecdf8d call 0xdeb7f0
00ecdf92 mov dword ptr [esi] eax
00ecdf94 xor eax eax
00ecdf96 mov dword ptr [ebx + 0xc] eax
00ecdf99 mov dword ptr [ebx + 0x10] eax
00ecdf9c mov dword ptr [ebx + 0x14] eax
00ecdf9f mov byte ptr [ebp - 4] 2
00ecdfa3 mov ecx ebx
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
