# FUN_00fbea82 (0x1dea82)

- Ticket: T-607
- RVA: `0x1dea82` / VA: `0xfbea82`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1404 bytes, decoded 1404 bytes, 337 instructions
- Body SHA256: `1c25a65675f11c466be8730c22488d9320f1f90a3164395873c7ebb2964d2d24`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1dea82.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dea82.txt`

<!-- procedure-contracts: 0x1dea82 -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x1e0187 (FUN_00fc0187), 0x1dd4fa (FUN_00fbd4fa), 0x10844 (FUN_00df0844), 0x2072b0 (FUN_00fe72b0), 0x32d6a8 (FUN_0110d6a8), 0x120ed (FUN_00df20ed), 0x1bf1e2 (FUN_00f9f1e2)
- Direct callers observed (1 total): 0x1d4689 (FUN_00fb451e)
- Branch census: `{"calls_direct": 32, "calls_indirect": 1, "jumps_conditional": 32, "jumps_direct": 7, "returns": 1}`
- Mnemonic profile: mov:123, push:39, call:33, cmp:24, add:18, pop:13, test:12, lea:10, jne:9, je:8, jmp:7, or:6
- SSE/FPU mnemonics: movsd
- Stack memory operands: 40
- Image immediates referenced: 0x1124a55, 0xe53a29, 0x123dc48, 0xfbeff8, 0x123da00, 0xfbeff8, 0x123d9fc, 0x123db2e

## Supported behavioral claims
A 337-instruction body over 1404 retained bytes with 1 observed direct caller. Mnemonic profile: mov:123, push:39, call:33, cmp:24, add:18, pop:13, test:12, lea:10, jne:9, je:8, jmp:7, or:6. Branch census: {"calls_direct": 32, "calls_indirect": 1, "jumps_conditional": 32, "jumps_direct": 7, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x1e0187 (FUN_00fc0187), 0x1dd4fa (FUN_00fbd4fa), 0x10844 (FUN_00df0844), 0x2072b0 (FUN_00fe72b0), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x1d4689 (FUN_00fb451e). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x1dea82; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 337 instructions)
```asm
00fbea82 push 0x4c
00fbea84 mov eax 0x1124a55
00fbea89 call 0xe53a29
00fbea8e mov eax dword ptr [0x12a8e18]
00fbea93 mov edx dword ptr [0x123dc48]
00fbea99 cmp edx dword ptr [eax + 0x64]
00fbea9c jne 0xfbeff8
00fbeaa2 mov esi dword ptr [0x123da00]
00fbeaa8 test esi esi
00fbeaaa js 0xfbeff8
00fbeab0 mov cl byte ptr [0x12a1a56]
00fbeab6 mov eax dword ptr [0x123d9fc]
00fbeabb mov edi dword ptr [0x129aa54]
00fbeac1 mov byte ptr [0x123db2e] cl
00fbeac7 test eax eax
00fbeac9 js 0xfbead8
00fbeacb imul eax eax 0xf70
00fbead1 mov dword ptr [eax + edi + 0x218] edx
00fbead8 imul eax esi 0xf70
00fbeade cmp cl byte ptr [eax + edi + 0x11]
00fbeae2 sete bl
00fbeae5 mov byte ptr [ebp - 0x44] bl
00fbeae8 call 0xfc0187
00fbeaed mov edi eax
00fbeaef mov al byte ptr [0x12a1a54]
00fbeaf4 mov byte ptr [ebp - 0x43] al
00fbeaf7 mov byte ptr [ebp - 0x58] al
00fbeafa mov al byte ptr [0x12a1a55]
00fbeaff mov dword ptr [ebp - 0x4c] edi
00fbeb02 mov byte ptr [ebp - 0x42] al
00fbeb05 call 0xfbd4fa
00fbeb0a mov al byte ptr [0x129aa0d]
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
