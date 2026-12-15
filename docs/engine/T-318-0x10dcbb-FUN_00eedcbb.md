# FUN_00eedcbb (0x10dcbb)

- Ticket: T-318
- RVA: `0x10dcbb` / VA: `0xeedcbb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 553 bytes, decoded 553 bytes, 149 instructions
- Body SHA256: `90366bedf33a6b9791aaa4f8f3621f2d9bbffa90a8497e4daf2a38ab16bda779`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-318-0x10dcbb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10dcbb.txt`

<!-- procedure-contracts: 0x10dcbb -->

## Observed static contract
- Direct callees observed: 0x2c7680 (FUN_010a7680), 0x27254d (FUN_0105254d), 0x2c76c0 (FUN_010a76c0), 0x32df68 (FUN_0110df68), 0x2c93c0 (FUN_010a93c0), 0x2c9320 (FUN_010a9320), 0x2cd8d0 (FUN_010ad8d0), 0x2c93e0 (FUN_010a93e0)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 9, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:28, push:20, mov:18, movsd:16, lea:10, call:9, addss:7, pop:6, subss:6, movaps:5, and:3, add:3
- SSE/FPU mnemonics: addss, cvtdq2ps, movsd, movss, mulss, subss
- Stack memory operands: 27
- Image immediates referenced: 0x10a7680, 0xeedede, 0xeedede, 0x105254d, 0x11fd15c, 0x11fdf40, 0x10a76c0, 0x110df68

## Supported behavioral claims
This body a 149-instruction body over 553 retained bytes with 0 observed direct callers. Mnemonic profile: movss:28, push:20, mov:18, movsd:16, lea:10, call:9, addss:7, pop:6. Branch census: {"calls_direct": 9, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2c7680 (FUN_010a7680), 0x27254d (FUN_0105254d), 0x2c76c0 (FUN_010a76c0), 0x32df68 (FUN_0110df68), 0x2c93c0 (FUN_010a93c0), 0x2c9320 (FUN_010a9320). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, cvtdq2ps, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0x10dcbb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 149 instructions)
```asm
00eedcbb push ebp
00eedcbc mov ebp esp
00eedcbe and esp 0xfffffff8
00eedcc1 sub esp 0x30
00eedcc4 push esi
00eedcc5 push edi
00eedcc6 push 0
00eedcc8 lea eax [esp + 0xc]
00eedccc push eax
00eedccd lea eax [esp + 0x20]
00eedcd1 push eax
00eedcd2 push 7
00eedcd4 push 0x1c
00eedcd6 pop edx
00eedcd7 push 4
00eedcd9 pop ecx
00eedcda call 0x10a7680
00eedcdf add esp 0x10
00eedce2 mov edi eax
00eedce4 cmp dword ptr [esp + 8] 0
00eedce9 je 0xeedede
00eedcef test edi edi
00eedcf1 je 0xeedede
00eedcf7 mov ecx dword ptr [0x13dc2a0]
00eedcfd mov esi dword ptr [0x126c0f0]
00eedd03 mov edx esi
00eedd05 movss xmm0 dword ptr [ecx + 0x90]
00eedd0d movss xmm4 dword ptr [ecx + 0xa0]
00eedd15 movss xmm3 dword ptr [ecx + 0xa4]
00eedd1d movss xmm5 dword ptr [ecx + 0xa8]
00eedd25 movss dword ptr [esp + 0xc] xmm0
00eedd2b movss xmm0 dword ptr [ecx + 0x94]
```

## Acceptance
The per-RVA result in [acceptance-t318.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t318.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-318` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
