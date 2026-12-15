# FUN_00ef1cca (0x111cca)

- Ticket: T-317
- RVA: `0x111cca` / VA: `0xef1cca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 314 bytes, decoded 314 bytes, 125 instructions
- Body SHA256: `a3a7b2e42d02f33ebf41bec1c0b2f96c583e93752f4d1bd06641a79f214ed826`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-317-0x111cca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x111cca.txt`

<!-- procedure-contracts: 0x111cca -->

## Observed static contract
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b), 0x26a9c6 (FUN_0104a9c6), 0x26ffa9 (FUN_0104ffa9), 0x26ff3d (FUN_0104ff3d), 0x26ff5d (FUN_0104ff5d), 0x272581 (FUN_01052581), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 9, "jumps_conditional": 5, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:46, push:17, inc:11, call:9, pop:7, sub:5, cmp:5, jmp:4, add:4, jle:4, imul:2, movzx:2
- SSE/FPU mnemonics: none
- Stack memory operands: 16
- Image immediates referenced: 0xe52e9b, 0xe52e9b, 0xef1d7c, 0xef1d74, 0x104a9c6, 0x104ffa9, 0xef1d37, 0xef1d32

## Supported behavioral claims
This body a 125-instruction body over 314 retained bytes with 0 observed direct callers. Mnemonic profile: mov:46, push:17, inc:11, call:9, pop:7, sub:5, cmp:5, jmp:4. Branch census: {"calls_direct": 9, "jumps_conditional": 5, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b), 0x26a9c6 (FUN_0104a9c6), 0x26ffa9 (FUN_0104ffa9), 0x26ff3d (FUN_0104ff3d), 0x26ff5d (FUN_0104ff5d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x111cca; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 125 instructions)
```asm
00ef1cca push ebp
00ef1ccb mov ebp esp
00ef1ccd sub esp 0x18
00ef1cd0 push ebx
00ef1cd1 push esi
00ef1cd2 mov esi ecx
00ef1cd4 push edi
00ef1cd5 mov ecx dword ptr [esi + 0x1c]
00ef1cd8 sub ecx dword ptr [esi + 0x14]
00ef1cdb mov eax dword ptr [esi + 0x20]
00ef1cde inc ecx
00ef1cdf sub eax dword ptr [esi + 0x18]
00ef1ce2 mov ebx dword ptr [esi + 0x28]
00ef1ce5 inc eax
00ef1ce6 mov edi dword ptr [esi + 0x2c]
00ef1ce9 imul eax ecx
00ef1cec mov dword ptr [esi + 0x30] 1
00ef1cf3 mov dword ptr [ebp - 0x14] ebx
00ef1cf6 mov dword ptr [ebp - 0x18] edi
00ef1cf9 push eax
00ef1cfa call 0xe52e9b
00ef1cff mov ecx dword ptr [esi + 0xc]
00ef1d02 sub ecx dword ptr [esi + 4]
00ef1d05 mov dword ptr [esi + 0x28] eax
00ef1d08 inc ecx
00ef1d09 mov eax dword ptr [esi + 0x10]
00ef1d0c sub eax dword ptr [esi + 8]
00ef1d0f inc eax
00ef1d10 imul eax ecx
00ef1d13 push eax
00ef1d14 call 0xe52e9b
00ef1d19 pop ecx
```

## Acceptance
The per-RVA result in [acceptance-t317.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t317.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-317` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
