# FUN_00e18bec (0x38bec)

- Ticket: T-330
- RVA: `0x38bec` / VA: `0xe18bec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 112 bytes, decoded 112 bytes, 35 instructions
- Body SHA256: `d4722baa399733575b14f396c4071410b9b372d688a4b9299ac944a18c767b10`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x38bec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x38bec.txt`

<!-- procedure-contracts: 0x38bec -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x25b2c (FUN_00e05b2c), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x21d208 (FUN_00ffd130)
- Branch census: `{"calls_direct": 3, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: mov:17, push:6, call:5, lea:3, xor:2, inc:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x111aba4, 0xe539f5, 0x11be1a8, 0x1133270, 0x11333b8, 0x11be1b4, 0xe05b2c, 0xe539be

## Supported behavioral claims
This body a 35-instruction body over 112 retained bytes with 1 observed direct callers. Mnemonic profile: mov:17, push:6, call:5, lea:3, xor:2, inc:1, ret:1. Branch census: {"calls_direct": 3, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x25b2c (FUN_00e05b2c), 0x739be (__EH_epilog3). Direct callers (sample): 0x21d208 (FUN_00ffd130). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x38bec; no runtime behavior is claimed.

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
00e18bec push 8
00e18bee mov eax 0x111aba4
00e18bf3 call 0xe539f5
00e18bf8 mov edi ecx
00e18bfa mov dword ptr [ebp - 0x14] edi
00e18bfd xor ebx ebx
00e18bff lea ecx [edi + 0x60]
00e18c02 mov dword ptr [ebp - 0x10] ebx
00e18c05 mov dword ptr [edi] 0x11be1a8
00e18c0b call dword ptr [0x1133270]
00e18c11 push ebx
00e18c12 push ebx
00e18c13 lea esi [edi + 0x10]
00e18c16 mov dword ptr [ebp - 4] ebx
00e18c19 push esi
00e18c1a mov ecx edi
00e18c1c mov dword ptr [ebp - 0x10] 1
00e18c23 call dword ptr [0x11333b8]
00e18c29 xor ecx ecx
00e18c2b inc ecx
00e18c2c mov dword ptr [ebp - 4] ecx
00e18c2f mov eax dword ptr [edi]
00e18c31 push ecx
00e18c32 push dword ptr [ebp + 8]
00e18c35 mov ecx esi
00e18c37 mov eax dword ptr [eax + 4]
00e18c3a mov dword ptr [edi + eax] 0x11be1b4
00e18c41 mov eax dword ptr [edi]
00e18c43 mov edx dword ptr [eax + 4]
00e18c46 lea eax [edx - 0x60]
00e18c49 mov dword ptr [edx + edi - 4] eax
00e18c4d call 0xe05b2c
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
