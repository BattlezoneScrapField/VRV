# FUN_00f2d2bb (0x14d2bb)

- Ticket: T-327
- RVA: `0x14d2bb` / VA: `0xf2d2bb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 127 bytes, decoded 127 bytes, 42 instructions
- Body SHA256: `bd081a288230ce4ab0fbdb7c17605c8ec1d53853510896feeabd0348133a8ca3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0x14d2bb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14d2bb.txt`

<!-- procedure-contracts: 0x14d2bb -->

## Observed static contract
- Direct callees observed: 0x14c2b7 (FUN_00f2c2b7), 0x190e4 (FUN_00df90e4), 0xb26e (FUN_00deb26e), 0x15259d (FUN_00f3259d)
- Direct callers observed (2 total): 0x1c79c (FUN_00dfc796), 0x205b5 (FUN_00e005a9)
- Branch census: `{"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:12, push:10, pop:6, call:5, xor:3, lea:2, je:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1121748, 0x123c034, 0x119e8d8, 0xf2c2b7, 0xf2d303, 0x1133770, 0xdf90e4, 0xdeb26e

## Supported behavioral claims
This body a 42-instruction body over 127 retained bytes with 2 observed direct callers. Mnemonic profile: mov:12, push:10, pop:6, call:5, xor:3, lea:2, je:1, and:1. Branch census: {"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x14c2b7 (FUN_00f2c2b7), 0x190e4 (FUN_00df90e4), 0xb26e (FUN_00deb26e), 0x15259d (FUN_00f3259d). Direct callers (sample): 0x1c79c (FUN_00dfc796), 0x205b5 (FUN_00e005a9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14d2bb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 42 instructions)
```asm
00f2d2bb push ebp
00f2d2bc mov ebp esp
00f2d2be push -1
00f2d2c0 push 0x1121748
00f2d2c5 mov eax dword ptr fs:[0]
00f2d2cb push eax
00f2d2cc push esi
00f2d2cd push edi
00f2d2ce mov eax dword ptr [0x123c034]
00f2d2d3 xor eax ebp
00f2d2d5 push eax
00f2d2d6 lea eax [ebp - 0xc]
00f2d2d9 mov dword ptr fs:[0] eax
00f2d2df mov edi ecx
00f2d2e1 mov dword ptr [edi] 0x119e8d8
00f2d2e7 call 0xf2c2b7
00f2d2ec mov eax dword ptr [edi + 0x900]
00f2d2f2 xor eax edi
00f2d2f4 xor eax 0xbfd13ab8
00f2d2f9 je 0xf2d303
00f2d2fb push eax
00f2d2fc call dword ptr [0x1133770]
00f2d302 pop ecx
00f2d303 lea esi [edi + 0x86c]
00f2d309 mov ecx esi
00f2d30b call 0xdf90e4
00f2d310 push 8
00f2d312 push dword ptr [esi]
00f2d314 call 0xdeb26e
00f2d319 and dword ptr [esi] 0
00f2d31c pop ecx
00f2d31d pop ecx
```

## Acceptance
The per-RVA result in [acceptance-t327.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t327.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-327` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
