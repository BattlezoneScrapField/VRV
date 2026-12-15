# FUN_00f6aa7c (0x18aa7c)

- Ticket: T-324
- RVA: `0x18aa7c` / VA: `0xf6aa7c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 942 bytes, decoded 942 bytes, 218 instructions
- Body SHA256: `3cb6e080ce202132bca678ad84f1ec23bc67f2d2e4832bcb6c6e5a583af3d164`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-324-0x18aa7c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18aa7c.txt`

<!-- procedure-contracts: 0x18aa7c -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x13d950 (FUN_00f1d950), 0x181c71 (FUN_00f61c71), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x155d53 (FUN_00f35d53), 0x7458d (memset), 0x32c613 (FUN_0110c613)
- Direct callers observed (1 total): 0x18aff7 (unnamed)
- Branch census: `{"calls_direct": 18, "jumps_conditional": 8, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:59, push:38, and:19, call:18, movss:12, xor:9, cmp:8, add:8, lea:5, inc:4, movaps:4, movups:4
- SSE/FPU mnemonics: divss, movss
- Stack memory operands: 24
- Image immediates referenced: 0x1123573, 0xe539f5, 0xf1d950, 0x11a6b24, 0xf61c71, 0xf6ab30, 0x11a6a38, 0x1185e58

## Supported behavioral claims
This body a 218-instruction body over 942 retained bytes with 1 observed direct callers. Mnemonic profile: mov:59, push:38, and:19, call:18, movss:12, xor:9, cmp:8, add:8. Branch census: {"calls_direct": 18, "jumps_conditional": 8, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x13d950 (FUN_00f1d950), 0x181c71 (FUN_00f61c71), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x155d53 (FUN_00f35d53). Direct callers (sample): 0x18aff7 (unnamed). SSE/FPU mnemonics: divss, movss. These are static observations from the retained linear decode of 0x18aa7c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 218 instructions)
```asm
00f6aa7c push 0x10
00f6aa7e mov eax 0x1123573
00f6aa83 call 0xe539f5
00f6aa88 mov esi ecx
00f6aa8a mov dword ptr [ebp - 0x18] esi
00f6aa8d push dword ptr [ebp + 8]
00f6aa90 call 0xf1d950
00f6aa95 and dword ptr [ebp - 4] 0
00f6aa99 lea ecx [esi + 0x950]
00f6aa9f mov dword ptr [esi] 0x11a6b24
00f6aaa5 and dword ptr [esi + 0x85c] 0
00f6aaac and dword ptr [esi + 0x86c] 0
00f6aab3 and dword ptr [esi + 0x87c] 0
00f6aaba mov dword ptr [esi + 0x88c] 0x3f800000
00f6aac4 call 0xf61c71
00f6aac9 mov ecx dword ptr [0x12a23b0]
00f6aacf xor eax eax
00f6aad1 inc eax
00f6aad2 mov dword ptr [ebp - 0x10] eax
00f6aad5 cmp ecx 0x9b0
00f6aadb jae 0xf6ab30
00f6aadd push 0x28
00f6aadf pop edx
00f6aae0 push ecx
00f6aae1 mov edi 0x11a6a38
00f6aae6 mov dword ptr [0xb642064] eax
00f6aaeb mov byte ptr [0xb642069] al
00f6aaf0 mov dword ptr [0xb642060] 0x1185e58
00f6aafa mov dword ptr [0xb642058] edi
00f6ab00 mov dword ptr [0xb64205c] edx
00f6ab06 mov eax dword ptr [esi + 0x478]
00f6ab0c push 0x9b0
```

## Acceptance
The per-RVA result in [acceptance-t324.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t324.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-324` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
