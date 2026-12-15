# FUN_00f8cfe7 (0x1acfe7)

- Ticket: T-538
- RVA: `0x1acfe7` / VA: `0xf8cfe7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 329 bytes, decoded 329 bytes, 92 instructions
- Body SHA256: `8d42e639c4f105536d5fd2da2a9c8df9c7a77e119e2126f5f330cb59726fdbab`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-538-0x1acfe7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1acfe7.txt`

<!-- procedure-contracts: 0x1acfe7 -->

## Observed static contract
- Direct callees observed: 0x21f83f (FUN_00fff83f)
- Direct callers observed (1 total): 0x1acbe4 (unnamed)
- Branch census: `{"calls_direct": 1, "calls_indirect": 3, "jumps_conditional": 7, "returns": 1}`
- Mnemonic profile: mov:17, push:10, pop:10, movss:6, cmp:5, subss:5, call:4, movsd:4, cvtps2pd:3, fstp:3, je:2, xor:2
- SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss, subss
- Stack memory operands: 16
- Image immediates referenced: 0xfff83f, 0x11fd428, 0x11337d4, 0xf8d118, 0xf8d10d, 0xf8d10d, 0x11337dc, 0xf8d0ff

## Supported behavioral claims
A 92-instruction body over 329 retained bytes with 1 observed direct caller. Mnemonic profile: mov:17, push:10, pop:10, movss:6, cmp:5, subss:5, call:4, movsd:4, cvtps2pd:3, fstp:3, je:2, xor:2. Branch census: {"calls_direct": 1, "calls_indirect": 3, "jumps_conditional": 7, "returns": 1}. Resolved callees (sample): 0x21f83f (FUN_00fff83f). Direct callers (sample): 0x1acbe4 (unnamed). SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0x1acfe7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 92 instructions)
```asm
00f8cfe7 push ebp
00f8cfe8 mov ebp esp
00f8cfea and esp 0xfffffff8
00f8cfed sub esp 0x14
00f8cff0 mov ecx dword ptr [0x12a2ec0]
00f8cff6 push ebx
00f8cff7 mov ebx dword ptr [0x1263dc0]
00f8cffd push esi
00f8cffe push edi
00f8cfff mov dword ptr [esp + 0x1c] edx
00f8d003 mov dword ptr [esp + 0x14] ebx
00f8d007 call 0xfff83f
00f8d00c push ecx
00f8d00d push ecx
00f8d00e movsd xmm0 qword ptr [eax + 0x90]
00f8d016 mulsd xmm0 qword ptr [0x11fd428]
00f8d01e cvtpd2ps xmm0 xmm0
00f8d022 cvtps2pd xmm0 xmm0
00f8d025 movsd qword ptr [esp] xmm0
00f8d02a call dword ptr [0x11337d4]
00f8d030 mov eax dword ptr [ebx + 4]
00f8d033 pop ecx
00f8d034 fstp dword ptr [esp + 0x14]
00f8d038 pop ecx
00f8d039 mov esi dword ptr [eax]
00f8d03b cmp esi eax
00f8d03d je 0xf8d118
00f8d043 mov eax ebx
00f8d045 mov ebx dword ptr [esi + 0xc]
00f8d048 cmp dword ptr [ebx + 4] 0
00f8d04c je 0xf8d10d
00f8d052 xor edi edi
```

## Acceptance
The per-RVA result in [acceptance-t538.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t538.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-538` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
