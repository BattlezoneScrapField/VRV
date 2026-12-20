# FUN_00f01dde (0x121dde)

- Ticket: T-606
- RVA: `0x121dde` / VA: `0xf01dde`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 2005 bytes, decoded 2005 bytes, 599 instructions
- Body SHA256: `1cca810766934bb54d4cf30aa04a1f58e65eb7aec99dd47c5b5ce7794d11b26f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x121dde.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x121dde.txt`

<!-- procedure-contracts: 0x121dde -->

## Observed static contract
- Direct callees observed: 0x9f9ca (IFace_SetString), 0x318e53 (FUN_010f8e53), 0x9f990 (IFace_GetString), 0x16a8b3 (FUN_00f4a8b3), 0x32dd81 (FUN_0110dd81), 0x16ac31 (FUN_00f4ac31), 0x2c2100 (FUN_010a2100), 0x315a69 (FUN_010f5a69)
- Direct callers observed (1 total): 0x120f29 (unnamed)
- Branch census: `{"calls_direct": 64, "calls_indirect": 25, "jumps_conditional": 39, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: push:160, mov:140, call:89, lea:50, add:32, test:29, je:27, pop:19, cmp:9, xor:8, jne:6, and:6
- SSE/FPU mnemonics: movss
- Stack memory operands: 80
- Image immediates referenced: 0x123c034, 0x1185e00, 0x11985d8, 0xe7f9ca, 0x10f8e53, 0xf01e4f, 0xf01e6b, 0xf01e87

## Supported behavioral claims
A 599-instruction body over 2005 retained bytes with 1 observed direct caller. Mnemonic profile: push:160, mov:140, call:89, lea:50, add:32, test:29, je:27, pop:19, cmp:9, xor:8, jne:6, and:6. Branch census: {"calls_direct": 64, "calls_indirect": 25, "jumps_conditional": 39, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x9f9ca (IFace_SetString), 0x318e53 (FUN_010f8e53), 0x9f990 (IFace_GetString), 0x16a8b3 (FUN_00f4a8b3), 0x32dd81 (FUN_0110dd81), 0x16ac31 (FUN_00f4ac31). Direct callers (sample): 0x120f29 (unnamed). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x121dde; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 599 instructions)
```asm
00f01dde push ebp
00f01ddf mov ebp esp
00f01de1 sub esp 0x51c
00f01de7 mov eax dword ptr [0x123c034]
00f01dec xor eax ebp
00f01dee mov dword ptr [ebp - 4] eax
00f01df1 push ebx
00f01df2 push esi
00f01df3 push edi
00f01df4 mov bl cl
00f01df6 push 0x1185e00
00f01dfb push 0x11985d8
00f01e00 mov byte ptr [ebp - 0x511] bl
00f01e06 call 0xe7f9ca
00f01e0b pop ecx
00f01e0c pop ecx
00f01e0d mov ecx dword ptr [0x126d5b4]
00f01e13 call 0x10f8e53
00f01e18 mov ecx dword ptr [0x126d5b0]
00f01e1e xor esi esi
00f01e20 inc esi
00f01e21 push esi
00f01e22 mov eax dword ptr [ecx]
00f01e24 call dword ptr [eax + 0x34]
00f01e27 mov ecx dword ptr [0x126d5b0]
00f01e2d push esi
00f01e2e mov eax dword ptr [ecx]
00f01e30 call dword ptr [eax + 0x38]
00f01e33 mov ecx dword ptr [0x126d594]
00f01e39 test ecx ecx
00f01e3b je 0xf01e4f
00f01e3d mov eax dword ptr [ecx]
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
