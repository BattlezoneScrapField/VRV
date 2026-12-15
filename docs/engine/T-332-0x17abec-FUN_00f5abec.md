# FUN_00f5abec (0x17abec)

- Ticket: T-332
- RVA: `0x17abec` / VA: `0xf5abec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 163 bytes, decoded 163 bytes, 47 instructions
- Body SHA256: `519e7a952ba3f64e2c5bf9037cdbe47010e3cdfd1f31ae971dbebba53bfffe37`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x17abec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17abec.txt`

<!-- procedure-contracts: 0x17abec -->

## Observed static contract
- Direct callees observed: 0xe09d (FUN_00dee09d)
- Direct callers observed (5 total): 0x179eb3 (FUN_00f59eb0), 0x179ee2 (FUN_00f59edf), 0x179f34 (FUN_00f59f13), 0x17a1f8 (FUN_00f5a061), 0x17b027 (FUN_00f5b014)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, movsd:6, push:4, pop:3, movss:2, mulss:2, cvtps2pd:2, subsd:2, addsd:2, call:2, jmp:2, je:2
- SSE/FPU mnemonics: addsd, cvtps2pd, movsd, movss, mulss, subsd
- Stack memory operands: 4
- Image immediates referenced: 0x1246530, 0x1246538, 0x1246530, 0x1246538, 0xdee09d, 0xf5ac80, 0xf5ac7d, 0xf5ac8b

## Supported behavioral claims
This body a 47-instruction body over 163 retained bytes with 5 observed direct callers. Mnemonic profile: mov:9, movsd:6, push:4, pop:3, movss:2, mulss:2, cvtps2pd:2, subsd:2. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xe09d (FUN_00dee09d). Direct callers (sample): 0x179eb3 (FUN_00f59eb0), 0x179ee2 (FUN_00f59edf), 0x179f34 (FUN_00f59f13), 0x17a1f8 (FUN_00f5a061), 0x17b027 (FUN_00f5b014). SSE/FPU mnemonics: addsd, cvtps2pd, movsd, movss, mulss, subsd. These are static observations from the retained linear decode of 0x17abec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 47 instructions)
```asm
00f5abec push ebp
00f5abed mov ebp esp
00f5abef sub esp 0x10
00f5abf2 movss xmm0 dword ptr [ecx + 0x80]
00f5abfa mulss xmm0 dword ptr [0x12facd8]
00f5ac02 push ebx
00f5ac03 push esi
00f5ac04 push edi
00f5ac05 cvtps2pd xmm1 xmm0
00f5ac08 movsd xmm0 qword ptr [0x1246530]
00f5ac10 subsd xmm1 xmm0
00f5ac14 movsd xmm0 qword ptr [0x1246538]
00f5ac1c addsd xmm0 xmm1
00f5ac20 movsd qword ptr [ebp - 0x10] xmm0
00f5ac25 movss xmm0 dword ptr [ecx + 0x88]
00f5ac2d mulss xmm0 dword ptr [0x12facd8]
00f5ac35 mov ecx dword ptr [ebp - 0x10]
00f5ac38 cvtps2pd xmm1 xmm0
00f5ac3b movsd xmm0 qword ptr [0x1246530]
00f5ac43 subsd xmm1 xmm0
00f5ac47 movsd xmm0 qword ptr [0x1246538]
00f5ac4f addsd xmm0 xmm1
00f5ac53 movsd qword ptr [ebp - 8] xmm0
00f5ac58 mov edx dword ptr [ebp - 8]
00f5ac5b call 0xdee09d
00f5ac60 mov edi dword ptr [eax]
00f5ac62 mov ebx dword ptr [eax + 4]
00f5ac65 jmp 0xf5ac80
00f5ac67 mov esi dword ptr [edi]
00f5ac69 mov ecx esi
00f5ac6b mov eax dword ptr [esi]
00f5ac6d call dword ptr [eax + 0x60]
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
