# FUN_00ea1a7f (0xc1a7f)

- Ticket: T-299
- RVA: `0xc1a7f` / VA: `0xea1a7f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 786 bytes, decoded 786 bytes, 189 instructions
- Body SHA256: `b07bfd79d7d02a38fbe50f5b490d4c438f69fabd4b6be5d3f9aa872b236555f5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-299-0xc1a7f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc1a7f.txt`

<!-- procedure-contracts: 0xc1a7f -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0x219706 (FUN_00ff9706), 0xc9d6 (FUN_00dec9d6), 0xc9b0 (FUN_00dec9b0), 0xa4edf (FUN_00e84edf), 0xabb1 (FUN_00deabb1), 0x271d6b (FUN_01051d6b), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0xc1993 (FUN_00ea1966)
- Branch census: `{"calls_direct": 8, "calls_indirect": 2, "jumps_conditional": 15, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:38, mov:32, push:19, mulss:16, call:10, test:8, je:7, cmp:6, addss:6, pop:6, and:5, lea:5
- SSE/FPU mnemonics: addss, comiss, cvtps2pd, divss, movsd, movss, mulss, subss
- Stack memory operands: 55
- Image immediates referenced: 0x123c034, 0xdeabb1, 0x11fd8a0, 0xea1af0, 0xea1af5, 0x11fd1d4, 0x12593f0, 0xff9706

## Supported behavioral claims
This body a 189-instruction body over 786 retained bytes with 1 observed direct callers. Mnemonic profile: movss:38, mov:32, push:19, mulss:16, call:10, test:8, je:7, cmp:6. Branch census: {"calls_direct": 8, "calls_indirect": 2, "jumps_conditional": 15, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1), 0x219706 (FUN_00ff9706), 0xc9d6 (FUN_00dec9d6), 0xc9b0 (FUN_00dec9b0), 0xa4edf (FUN_00e84edf), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xc1993 (FUN_00ea1966). SSE/FPU mnemonics: addss, comiss, cvtps2pd, divss, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0xc1a7f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 189 instructions)
```asm
00ea1a7f push ebp
00ea1a80 mov ebp esp
00ea1a82 and esp 0xfffffff8
00ea1a85 sub esp 0x844
00ea1a8b mov eax dword ptr [0x123c034]
00ea1a90 xor eax esp
00ea1a92 mov dword ptr [esp + 0x840] eax
00ea1a99 push ebx
00ea1a9a push esi
00ea1a9b push edi
00ea1a9c movss dword ptr [esp + 0x24] xmm1
00ea1aa2 mov esi ecx
00ea1aa4 call 0xdeabb1
00ea1aa9 movss xmm1 dword ptr [esp + 0x24]
00ea1aaf mov ebx eax
00ea1ab1 mov eax dword ptr [esi]
00ea1ab3 mov ecx esi
00ea1ab5 movss xmm4 dword ptr [0x11fd8a0]
00ea1abd and dword ptr [esp + 0x3c] 0
00ea1ac2 mulss xmm1 xmm1
00ea1ac6 movss dword ptr [esp + 0x38] xmm4
00ea1acc movss dword ptr [esp + 0x40] xmm1
00ea1ad2 call dword ptr [eax + 0xcc]
00ea1ad8 test al al
00ea1ada je 0xea1af0
00ea1adc mov eax dword ptr [esi + 0x478]
00ea1ae2 mov byte ptr [esp + 0x13] 0
00ea1ae7 cmp byte ptr [eax + 0x33bc] 0
00ea1aee jne 0xea1af5
00ea1af0 mov byte ptr [esp + 0x13] 1
00ea1af5 movss xmm2 dword ptr [esp + 0x24]
00ea1afb lea eax [esp + 0x48]
```

## Acceptance
The per-RVA result in [acceptance-t299.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t299.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-299` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
