# FUN_00f1e2fa (0x13e2fa)

- Ticket: T-481
- RVA: `0x13e2fa` / VA: `0xf1e2fa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 371 bytes, decoded 371 bytes, 129 instructions
- Body SHA256: `a16e63822110c9b376d68b0abbf8c46d03ad73e1d6833e06cbd7bc3241f37563`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-481-0x13e2fa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x13e2fa.txt`

<!-- procedure-contracts: 0x13e2fa -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (20 total): 0xb93a6 (FUN_00e9935b), 0xbe2db (FUN_00e9e2d0), 0x126dea (FUN_00f06de2), 0x126e0d (FUN_00f06e02), 0x126e4d (FUN_00f06e45), 0x126e70 (FUN_00f06e65), 0x12878a (FUN_00f0877f), 0x138f22 (FUN_00f18ed7)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 14, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:43, je:12, cmp:11, push:10, xor:10, inc:8, pop:8, test:8, jmp:4, add:2, setg:2, and:2
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0xf1e31f, 0xf1e315, 0xf1e3d3, 0xf1e3d3, 0xf1e3cb, 0xf1e3cb, 0xf1e3cb, 0xf1e3ce

## Supported behavioral claims
A 129-instruction body over 371 retained bytes with 20 observed direct callers. Mnemonic profile: mov:43, je:12, cmp:11, push:10, xor:10, inc:8, pop:8, test:8, jmp:4, add:2, setg:2, and:2. Branch census: {"calls_indirect": 1, "jumps_conditional": 14, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xb93a6 (FUN_00e9935b), 0xbe2db (FUN_00e9e2d0), 0x126dea (FUN_00f06de2), 0x126e0d (FUN_00f06e02), 0x126e4d (FUN_00f06e45), 0x126e70 (FUN_00f06e65). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x13e2fa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 129 instructions)
```asm
00f1e2fa push ebp
00f1e2fb mov ebp esp
00f1e2fd push ecx
00f1e2fe push ebx
00f1e2ff push esi
00f1e300 push edi
00f1e301 mov edi dword ptr [ecx + 0x478]
00f1e307 mov edx 0x1271000
00f1e30c mov dword ptr [ebp - 4] ecx
00f1e30f lea eax [edi + 0x33ec]
00f1e315 cmp dword ptr [eax + 0x14] 0x10
00f1e319 mov esi eax
00f1e31b jb 0xf1e31f
00f1e31d mov esi dword ptr [eax]
00f1e31f mov dword ptr [edx] esi
00f1e321 add eax 0x18
00f1e324 add edx 4
00f1e327 cmp edx 0x1271080
00f1e32d jl 0xf1e315
00f1e32f mov esi dword ptr [ebp + 8]
00f1e332 xor eax eax
00f1e334 cmp dword ptr [0x128773c] 1
00f1e33b mov edx dword ptr [ebp - 4]
00f1e33e setg al
00f1e341 inc eax
00f1e342 mov dword ptr [esi] 0x1a
00f1e348 mov dword ptr [esi + 0x2c] eax
00f1e34b push 2
00f1e34d pop ebx
00f1e34e mov dword ptr [esi + 4] ebx
00f1e351 mov dword ptr [esi + 0x30] ebx
00f1e354 mov eax dword ptr [ecx + 0x2e8]
```

## Acceptance
The per-RVA result in [acceptance-t481.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t481.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-481` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
