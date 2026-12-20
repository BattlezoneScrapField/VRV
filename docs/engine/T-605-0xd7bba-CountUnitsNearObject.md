# CountUnitsNearObject (0xd7bba)

- Ticket: T-605
- RVA: `0xd7bba` / VA: `0xeb7bba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 281 bytes, decoded 281 bytes, 91 instructions
- Body SHA256: `ba7b476287b14307addd4af3dbab1c91ee1e0d6ef89447ce4df3c908e7506bbe`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd7bba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd7bba.txt`

<!-- procedure-contracts: 0xd7bba -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 10, "jumps_direct": 2, "returns": 2}`
- Mnemonic profile: mov:23, movss:11, push:6, test:6, jne:5, pop:5, je:4, call:4, mulss:3, cmp:3, comiss:2, leave:2
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 24
- Image immediates referenced: 0x11fd730, 0xeb7c0e, 0xdeb37d, 0xeb7bea, 0xdeabb1, 0xeb7c1e, 0x11fd7a4, 0xeb7cc0

## Supported behavioral claims
A 91-instruction body over 281 retained bytes with 0 observed direct callers. Mnemonic profile: mov:23, movss:11, push:6, test:6, jne:5, pop:5, je:4, call:4, mulss:3, cmp:3, comiss:2, leave:2. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 10, "jumps_direct": 2, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xd7bba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 91 instructions)
```asm
00eb7bba push ebp
00eb7bbb mov ebp esp
00eb7bbd sub esp 0x18
00eb7bc0 movss xmm0 dword ptr [0x11fd730]
00eb7bc8 comiss xmm0 dword ptr [ebp + 0xc]
00eb7bcc mov edx dword ptr [ebp + 0x14]
00eb7bcf mov ecx dword ptr [ebp + 8]
00eb7bd2 mov dword ptr [ebp - 0x14] edx
00eb7bd5 seta al
00eb7bd8 mov byte ptr [ebp - 1] al
00eb7bdb test al al
00eb7bdd je 0xeb7c0e
00eb7bdf call 0xdeb37d
00eb7be4 test eax eax
00eb7be6 jne 0xeb7bea
00eb7be8 leave
00eb7be9 ret
00eb7bea mov ecx eax
00eb7bec call 0xdeabb1
00eb7bf1 mov edx dword ptr [ebp - 0x14]
00eb7bf4 movss xmm0 dword ptr [eax + 0x30]
00eb7bf9 movss xmm1 dword ptr [eax + 0x38]
00eb7bfe movss dword ptr [ebp - 0xc] xmm0
00eb7c03 movss xmm0 dword ptr [ebp + 0xc]
00eb7c08 mulss xmm0 xmm0
00eb7c0c jmp 0xeb7c1e
00eb7c0e movss xmm0 dword ptr [0x11fd7a4]
00eb7c16 xorps xmm1 xmm1
00eb7c19 movss dword ptr [ebp - 0xc] xmm1
00eb7c1e mov eax dword ptr [0x126d8c4]
00eb7c23 push ebx
00eb7c24 mov ebx dword ptr [ebp + 0x10]
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
