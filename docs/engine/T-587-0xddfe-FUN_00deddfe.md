# FUN_00deddfe (0xddfe)

- Ticket: T-587
- RVA: `0xddfe` / VA: `0xdeddfe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 121 bytes, decoded 121 bytes, 50 instructions
- Body SHA256: `8fc014581d0a5d09a1b1b09d105cbf1880219870d14ff33c06026edf702e627b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-587-0xddfe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xddfe.txt`

<!-- procedure-contracts: 0xddfe -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0xb1e70 (unnamed), 0xb2e29 (unnamed)
- Branch census: `{"jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:31, lea:4, push:3, cmp:3, je:3, pop:3, movss:2, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 0
- Image immediates referenced: 0xdede75, 0xdede31, 0xdede5b

## Supported behavioral claims
A 50-instruction body over 121 retained bytes with 2 observed direct callers. Mnemonic profile: mov:31, lea:4, push:3, cmp:3, je:3, pop:3, movss:2, ret:1. Branch census: {"jumps_conditional": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xb1e70 (unnamed), 0xb2e29 (unnamed). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xddfe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 50 instructions)
```asm
00deddfe push esi
00deddff mov esi ecx
00dede01 cmp esi edx
00dede03 je 0xdede75
00dede05 movss xmm0 dword ptr [esi]
00dede09 mov eax dword ptr [edx]
00dede0b push ebx
00dede0c push edi
00dede0d lea edi [edx + 4]
00dede10 mov dword ptr [esi] eax
00dede12 lea ebx [esi + 4]
00dede15 movss dword ptr [edx] xmm0
00dede19 cmp ebx edi
00dede1b je 0xdede31
00dede1d mov ecx dword ptr [ebx]
00dede1f mov eax dword ptr [edi]
00dede21 mov dword ptr [ebx] eax
00dede23 mov dword ptr [edi] ecx
00dede25 mov ecx dword ptr [ebx + 4]
00dede28 mov eax dword ptr [edi + 4]
00dede2b mov dword ptr [ebx + 4] eax
00dede2e mov dword ptr [edi + 4] ecx
00dede31 lea edi [edx + 0xc]
00dede34 lea ebx [esi + 0xc]
00dede37 cmp ebx edi
00dede39 je 0xdede5b
00dede3b mov ecx dword ptr [ebx]
00dede3d mov eax dword ptr [edi]
00dede3f mov dword ptr [ebx] eax
00dede41 mov dword ptr [edi] ecx
00dede43 mov ecx dword ptr [ebx + 4]
00dede46 mov eax dword ptr [edi + 4]
```

## Acceptance
The per-RVA result in [acceptance-t587.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t587.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-587` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
