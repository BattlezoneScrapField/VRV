# FUN_00fb1af3 (0x1d1af3)

- Ticket: T-607
- RVA: `0x1d1af3` / VA: `0xfb1af3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 2136 bytes, decoded 2136 bytes, 641 instructions
- Body SHA256: `58691c634af87634f9216a641c6ede95e8afb2c31747542a191f27324d479e72`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1d1af3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d1af3.txt`

<!-- procedure-contracts: 0x1d1af3 -->

## Observed static contract
- Direct callees observed: 0x318e53 (FUN_010f8e53), 0x318e53 (FUN_010f8e53), 0x318e53 (FUN_010f8e53), 0x318e53 (FUN_010f8e53), 0x318e53 (FUN_010f8e53), 0x318e53 (FUN_010f8e53), 0x318e53 (FUN_010f8e53), 0x318e53 (FUN_010f8e53)
- Direct callers observed (1 total): 0x1d0bcb (FUN_00fb096a)
- Branch census: `{"calls_direct": 61, "calls_indirect": 3, "jumps_conditional": 53, "jumps_direct": 10, "returns": 1}`
- Mnemonic profile: mov:185, push:152, call:64, je:33, test:29, cmp:27, pop:27, xor:26, lea:14, add:11, jmp:10, jl:6
- SSE/FPU mnemonics: comiss, cvtdq2ps, cvtps2pd, movsd, movss, mulss
- Stack memory operands: 42
- Image immediates referenced: 0x123c034, 0xfb2336, 0xfb2336, 0xfb2336, 0x123da00, 0xfb2336, 0xfb2336, 0xfb2336

## Supported behavioral claims
A 641-instruction body over 2136 retained bytes with 1 observed direct caller. Mnemonic profile: mov:185, push:152, call:64, je:33, test:29, cmp:27, pop:27, xor:26, lea:14, add:11, jmp:10, jl:6. Branch census: {"calls_direct": 61, "calls_indirect": 3, "jumps_conditional": 53, "jumps_direct": 10, "returns": 1}. Resolved callees (sample): 0x318e53 (FUN_010f8e53), 0x318e53 (FUN_010f8e53), 0x318e53 (FUN_010f8e53), 0x318e53 (FUN_010f8e53), 0x318e53 (FUN_010f8e53), 0x318e53 (FUN_010f8e53). Direct callers (sample): 0x1d0bcb (FUN_00fb096a). SSE/FPU mnemonics: comiss, cvtdq2ps, cvtps2pd, movsd, movss, mulss. These are static observations from the retained linear decode of 0x1d1af3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 641 instructions)
```asm
00fb1af3 push ebp
00fb1af4 mov ebp esp
00fb1af6 and esp 0xfffffff8
00fb1af9 sub esp 0x134
00fb1aff mov eax dword ptr [0x123c034]
00fb1b04 xor eax esp
00fb1b06 mov dword ptr [esp + 0x130] eax
00fb1b0d cmp byte ptr [0x129aa10] 0
00fb1b14 push ebx
00fb1b15 push esi
00fb1b16 mov ebx ecx
00fb1b18 push edi
00fb1b19 mov dword ptr [esp + 0x1c] ebx
00fb1b1d jne 0xfb2336
00fb1b23 cmp byte ptr [0x12a229a] 0
00fb1b2a je 0xfb2336
00fb1b30 xor eax eax
00fb1b32 inc eax
00fb1b33 cmp dword ptr [0x129aa58] eax
00fb1b39 jl 0xfb2336
00fb1b3f cmp dword ptr [0x123da00] 0
00fb1b46 jl 0xfb2336
00fb1b4c cmp dword ptr [0x12a2334] 0
00fb1b53 je 0xfb2336
00fb1b59 mov edx dword ptr [0x12a2338]
00fb1b5f test edx edx
00fb1b61 je 0xfb2336
00fb1b67 movzx ecx byte ptr [0x129a9fc]
00fb1b6e mov eax ebx
00fb1b70 sub eax dword ptr [0xb6da32c]
00fb1b76 cmp eax 0xfa
00fb1b7b push 1
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
