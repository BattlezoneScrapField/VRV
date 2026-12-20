# FUN_00fb32ae (0x1d32ae)

- Ticket: T-607
- RVA: `0x1d32ae` / VA: `0xfb32ae`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 124 bytes, decoded 124 bytes, 35 instructions
- Body SHA256: `5bc58dcc1e235844b6c63919feaca7083c6356d327bcd2c2c356163330aeb084`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1d32ae.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d32ae.txt`

<!-- procedure-contracts: 0x1d32ae -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (18 total): 0x1c3507 (FUN_00fa334f), 0x1c492b (FUN_00fa4269), 0x1c4c2b (FUN_00fa4269), 0x1c5337 (FUN_00fa531a), 0x1cfc39 (FUN_00fafb15), 0x1d518d (FUN_00fb501e), 0x1d9999 (FUN_00fb93d7), 0x1dc518 (FUN_00fbc4c2)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:13, mov:9, pop:3, cmp:2, je:2, movzx:2, lea:1, call:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xfb3321, 0xfb3321, 0x11b143c, 0x11b1410, 0x11b1918, 0x110d6a8

## Supported behavioral claims
A 35-instruction body over 124 retained bytes with 18 observed direct callers. Mnemonic profile: push:13, mov:9, pop:3, cmp:2, je:2, movzx:2, lea:1, call:1, add:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x1c3507 (FUN_00fa334f), 0x1c492b (FUN_00fa4269), 0x1c4c2b (FUN_00fa4269), 0x1c5337 (FUN_00fa531a), 0x1cfc39 (FUN_00fafb15), 0x1d518d (FUN_00fb501e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d32ae; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00fb32ae push ebp
00fb32af mov ebp esp
00fb32b1 push esi
00fb32b2 mov esi ecx
00fb32b4 push edi
00fb32b5 mov edi dword ptr [ebp + 8]
00fb32b8 cmp dword ptr [esi + 0xc] edi
00fb32bb je 0xfb3321
00fb32bd cmp byte ptr [0x129aa2b] 0
00fb32c4 je 0xfb3321
00fb32c6 push dword ptr [ebp + 0x10]
00fb32c9 mov dword ptr [0xb642060] 0x11b143c
00fb32d3 lea eax [esi + 0x14]
00fb32d6 push dword ptr [ebp + 0xc]
00fb32d9 mov dword ptr [0xb642058] 0x11b1410
00fb32e3 push eax
00fb32e4 mov dword ptr [0xb64205c] 0x167f
00fb32ee mov dword ptr [0xb642064] 2
00fb32f8 mov byte ptr [0xb642069] 1
00fb32ff movzx eax byte ptr [esi + 0x11]
00fb3303 push eax
00fb3304 push dword ptr [esi]
00fb3306 movzx eax byte ptr [esi + 0x12]
00fb330a push eax
00fb330b push edi
00fb330c push dword ptr [esi + 0xc]
00fb330f push 0x11b1918
00fb3314 push 0xb642054
00fb3319 call 0x110d6a8
00fb331e add esp 0x28
00fb3321 mov dword ptr [esi + 0xc] edi
00fb3324 pop edi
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
