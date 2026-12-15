# FUN_00ed9bdf (0xf9bdf)

- Ticket: T-332
- RVA: `0xf9bdf` / VA: `0xed9bdf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 410 bytes, decoded 410 bytes, 121 instructions
- Body SHA256: `530a65d294dbbb5f97c7b39f95668b6243f7d9ea1281cc5b50dc656cf85cd081`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xf9bdf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf9bdf.txt`

<!-- procedure-contracts: 0xf9bdf -->

## Observed static contract
- Direct callees observed: 0x2c8fa0 (FUN_010a8fa0), 0x2cb5e0 (FUN_010ab5e0), 0xf9d79 (FUN_00ed9d79), 0x2b5ef0 (FUN_01095ef0), 0x2c8fa0 (FUN_010a8fa0), 0x2be0b0 (FUN_0109e0b0), 0x2be180 (FUN_0109e180), 0x2be5b0 (FUN_0109e5b0)
- Direct callers observed (1 total): 0x2702c0 (FUN_0105027a)
- Branch census: `{"calls_direct": 15, "jumps_conditional": 9, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:36, push:19, call:15, cmp:8, sub:5, pop:5, xor:4, je:4, jne:3, and:3, movss:3, inc:2
- SSE/FPU mnemonics: movss
- Stack memory operands: 13
- Image immediates referenced: 0xed9d72, 0x10a8fa0, 0xed9c1d, 0x10ab5e0, 0xed9d79, 0xed9d4a, 0x1095ef0, 0xed9d4a

## Supported behavioral claims
This body a 121-instruction body over 410 retained bytes with 1 observed direct callers. Mnemonic profile: mov:36, push:19, call:15, cmp:8, sub:5, pop:5, xor:4, je:4. Branch census: {"calls_direct": 15, "jumps_conditional": 9, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x2c8fa0 (FUN_010a8fa0), 0x2cb5e0 (FUN_010ab5e0), 0xf9d79 (FUN_00ed9d79), 0x2b5ef0 (FUN_01095ef0), 0x2c8fa0 (FUN_010a8fa0), 0x2be0b0 (FUN_0109e0b0). Direct callers (sample): 0x2702c0 (FUN_0105027a). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xf9bdf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 121 instructions)
```asm
00ed9bdf push ebp
00ed9be0 mov ebp esp
00ed9be2 sub esp 0x20
00ed9be5 push ebx
00ed9be6 push esi
00ed9be7 mov esi dword ptr [0x126aed8]
00ed9bed push edi
00ed9bee cmp dword ptr [esi + 0x24] 0
00ed9bf2 jne 0xed9d72
00ed9bf8 xor cl cl
00ed9bfa call 0x10a8fa0
00ed9bff mov eax dword ptr [0x12a2ec0]
00ed9c04 xor ebx ebx
00ed9c06 inc ebx
00ed9c07 mov dword ptr [esi + 0x24] ebx
00ed9c0a mov byte ptr [0x13dc251] bl
00ed9c10 cmp byte ptr [eax + 0x20bb] bl
00ed9c16 jne 0xed9c1d
00ed9c18 call 0x10ab5e0
00ed9c1d mov edi ebx
00ed9c1f push edi
00ed9c20 push dword ptr [ebp + 8]
00ed9c23 mov ecx esi
00ed9c25 call 0xed9d79
00ed9c2a cmp dword ptr [esi + 0x14] 0
00ed9c2e mov eax dword ptr [0x13dc280]
00ed9c33 mov dword ptr [ebp - 0xc] eax
00ed9c36 je 0xed9d4a
00ed9c3c mov edx edi
00ed9c3e mov ecx eax
00ed9c40 call 0x1095ef0
00ed9c45 mov dword ptr [ebp - 8] eax
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
