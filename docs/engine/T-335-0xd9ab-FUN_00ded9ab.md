# FUN_00ded9ab (0xd9ab)

- Ticket: T-335
- RVA: `0xd9ab` / VA: `0xded9ab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 63 bytes, decoded 63 bytes, 19 instructions
- Body SHA256: `f15f33f5ed4c9c7401aac87730a6ca8d074900d11f06aa9854f0b735eaa313bb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xd9ab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd9ab.txt`

<!-- procedure-contracts: 0xd9ab -->

## Observed static contract
- Direct callees observed: 0x336d50 (FUN_01116d50)
- Direct callers observed (15 total): 0xda8b (FUN_00ded9ea), 0x112a31 (FUN_00ef26c3), 0x113d74 (FUN_00ef3cde), 0x113dfb (FUN_00ef3d97), 0x1143b2 (FUN_00ef4347), 0x116035 (FUN_00ef5d2c), 0x13d469 (FUN_00f1d3c8), 0x141d60 (FUN_00f21d23)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:11, and:3, push:2, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1116d50

## Supported behavioral claims
This body a 19-instruction body over 63 retained bytes with 15 observed direct callers. Mnemonic profile: mov:11, and:3, push:2, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x336d50 (FUN_01116d50). Direct callers (sample): 0xda8b (FUN_00ded9ea), 0x112a31 (FUN_00ef26c3), 0x113d74 (FUN_00ef3cde), 0x113dfb (FUN_00ef3d97), 0x1143b2 (FUN_00ef4347), 0x116035 (FUN_00ef5d2c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd9ab; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00ded9ab push ebp
00ded9ac mov ebp esp
00ded9ae push dword ptr [ebp + 0xc]
00ded9b1 mov edx ecx
00ded9b3 and dword ptr [edx + 0x2c] 0
00ded9b7 and dword ptr [edx + 0x1c] 0
00ded9bb and dword ptr [edx + 0xc] 0
00ded9bf mov dword ptr [edx + 0x3c] 0x3f800000
00ded9c6 call 0x1116d50
00ded9cb mov ecx dword ptr [ebp + 8]
00ded9ce mov eax dword ptr [ecx]
00ded9d0 mov dword ptr [edx + 0x30] eax
00ded9d3 mov eax dword ptr [ecx + 4]
00ded9d6 mov dword ptr [edx + 0x34] eax
00ded9d9 mov eax dword ptr [ecx + 8]
00ded9dc mov dword ptr [edx + 0x38] eax
00ded9df mov dword ptr [edx + 0x3c] 0x3f800000
00ded9e6 pop ebp
00ded9e7 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
