# FUN_00e3cac6 (0x5cac6)

- Ticket: T-333
- RVA: `0x5cac6` / VA: `0xe3cac6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 92 bytes, decoded 92 bytes, 39 instructions
- Body SHA256: `cb7da0b5708dbfe8b22acc12610c124963030a393d53d097da597bd10cbfe44b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x5cac6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5cac6.txt`

<!-- procedure-contracts: 0x5cac6 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x5bac0 (FUN_00e3b9ac), 0x5badf (FUN_00e3b9ac)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, pop:4, mov:3, xor:3, test:2, inc:2, movaps:1, ucomisd:1, lahf:1, jnp:1, jle:1, mulsd:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 2
- Image immediates referenced: 0x11fd050, 0xe3cb1a, 0xe3cb16, 0x11fd560, 0x11339c0, 0xe3cb1a, 0xe3caf6, 0xe3cb1d

## Supported behavioral claims
This body a 39-instruction body over 92 retained bytes with 2 observed direct callers. Mnemonic profile: push:7, pop:4, mov:3, xor:3, test:2, inc:2, movaps:1, ucomisd:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x5bac0 (FUN_00e3b9ac), 0x5badf (FUN_00e3b9ac). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x5cac6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00e3cac6 push ebp
00e3cac7 mov ebp esp
00e3cac9 push ecx
00e3caca push ecx
00e3cacb movaps xmm0 xmm2
00e3cace ucomisd xmm0 qword ptr [0x11fd050]
00e3cad6 push ebx
00e3cad7 push esi
00e3cad8 push edi
00e3cad9 mov edi edx
00e3cadb mov ebx ecx
00e3cadd lahf
00e3cade test ah 0x44
00e3cae1 jnp 0xe3cb1a
00e3cae3 xor esi esi
00e3cae5 test edi edi
00e3cae7 jle 0xe3cb16
00e3cae9 mulsd xmm0 qword ptr [0x11fd560]
00e3caf1 movsd qword ptr [ebp - 8] xmm0
00e3caf6 movsx eax word ptr [ebx + esi*2]
00e3cafa push eax
00e3cafb call dword ptr [0x11339c0]
00e3cb01 pop ecx
00e3cb02 movd xmm0 eax
00e3cb06 cvtdq2pd xmm0 xmm0
00e3cb0a comisd xmm0 xmmword ptr [ebp - 8]
00e3cb0f ja 0xe3cb1a
00e3cb11 inc esi
00e3cb12 cmp esi edi
00e3cb14 jl 0xe3caf6
00e3cb16 xor eax eax
00e3cb18 jmp 0xe3cb1d
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
