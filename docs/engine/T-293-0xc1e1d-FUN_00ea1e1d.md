# FUN_00ea1e1d (0xc1e1d)

- Ticket: T-293
- RVA: `0xc1e1d` / VA: `0xea1e1d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 447 bytes, decoded 447 bytes, 115 instructions
- Body SHA256: `f6f9c49ee9802e311534c7c6e8288842b07c2d1c554ac077edc8cc538d6b96d9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-293-0xc1e1d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc1e1d.txt`

<!-- procedure-contracts: 0xc1e1d -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0xe09d (FUN_00dee09d), 0x24cc52 (FUN_0102cc52), 0xe8aff (FUN_00ec8aff), 0xa29ca (FUN_00e829ca), 0xabb1 (FUN_00deabb1), 0xe7a4c (FUN_00ec7a4c)
- Direct callers observed (3 total): 0xc2715 (FUN_00ea26b7), 0xc2783 (FUN_00ea2756), 0xc27d7 (unnamed)
- Branch census: `{"calls_direct": 8, "calls_indirect": 1, "jumps_conditional": 11, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:37, call:9, je:7, movsd:6, push:5, cmp:5, sub:4, movss:4, mulss:4, test:4, jne:3, add:3
- SSE/FPU mnemonics: addsd, addss, cvtps2pd, cvttss2si, movsd, movss, mulss, subsd
- Stack memory operands: 10
- Image immediates referenced: 0xea1f65, 0xea1f5c, 0xea1fd7, 0xea1f5a, 0x11fd520, 0x11fd1d4, 0xf36c88, 0xea1ea2

## Supported behavioral claims
This body a 115-instruction body over 447 retained bytes with 3 observed direct callers. Mnemonic profile: mov:37, call:9, je:7, movsd:6, push:5, cmp:5, sub:4, movss:4. Branch census: {"calls_direct": 8, "calls_indirect": 1, "jumps_conditional": 11, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0xe09d (FUN_00dee09d), 0x24cc52 (FUN_0102cc52), 0xe8aff (FUN_00ec8aff), 0xa29ca (FUN_00e829ca). Direct callers (sample): 0xc2715 (FUN_00ea26b7), 0xc2783 (FUN_00ea2756), 0xc27d7 (unnamed). SSE/FPU mnemonics: addsd, addss, cvtps2pd, cvttss2si, movsd, movss, mulss, subsd. These are static observations from the retained linear decode of 0xc1e1d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 115 instructions)
```asm
00ea1e1d push ebp
00ea1e1e mov ebp esp
00ea1e20 mov eax dword ptr [ebp + 8]
00ea1e23 sub esp 0x10
00ea1e26 push edi
00ea1e27 mov edi ecx
00ea1e29 sub eax 0
00ea1e2c je 0xea1f65
00ea1e32 sub eax 1
00ea1e35 je 0xea1f5c
00ea1e3b sub eax 1
00ea1e3e jne 0xea1fd7
00ea1e44 mov eax dword ptr [0x12a8e18]
00ea1e49 mov ecx dword ptr [eax + 0x60]
00ea1e4c cmp ecx dword ptr [edi + 0xd4]
00ea1e52 jle 0xea1f5a
00ea1e58 movss xmm0 dword ptr [eax + 0xc8]
00ea1e60 mulss xmm0 dword ptr [0x11fd520]
00ea1e68 push ebx
00ea1e69 addss xmm0 dword ptr [0x11fd1d4]
00ea1e71 cvttss2si eax xmm0
00ea1e75 add eax ecx
00ea1e77 mov ecx dword ptr [edi + 0x124]
00ea1e7d mov dword ptr [edi + 0xd4] eax
00ea1e83 call 0xf36c88
00ea1e88 mov ecx dword ptr [edi + 0x14]
00ea1e8b mov dword ptr [edi + 0xb4] eax
00ea1e91 test eax eax
00ea1e93 jne 0xea1ea2
00ea1e95 xor ebx ebx
00ea1e97 mov dword ptr [edi + 0xb4] ecx
00ea1e9d jmp 0xea1f45
```

## Acceptance
The per-RVA result in [acceptance-t293.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t293.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-293` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
