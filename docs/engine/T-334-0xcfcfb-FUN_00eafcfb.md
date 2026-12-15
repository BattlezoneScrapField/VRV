# FUN_00eafcfb (0xcfcfb)

- Ticket: T-334
- RVA: `0xcfcfb` / VA: `0xeafcfb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 397 bytes, decoded 397 bytes, 114 instructions
- Body SHA256: `dcf2ae07ce8b27e2cb202479f520627b1a1351fb25632a142ccf0e46f266367a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xcfcfb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcfcfb.txt`

<!-- procedure-contracts: 0xcfcfb -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xa1bb7 (FUN_00e81bb7), 0xe6a84 (FUN_00ec6a84), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xe7c2b (FUN_00ec7c2b), 0xcfaa5 (FUN_00eafaa5)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 12, "jumps_conditional": 12, "jumps_direct": 7, "returns": 1}`
- Mnemonic profile: mov:33, call:12, push:8, je:8, jmp:7, cmp:5, movss:5, lea:4, pop:4, subss:4, mulss:4, test:3
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 4
- Image immediates referenced: 0xeafdf5, 0xdeb37d, 0xe81bb7, 0xeafd46, 0xeafdf3, 0xeafd5e, 0xeafd5e, 0xeafd72

## Supported behavioral claims
This body a 114-instruction body over 397 retained bytes with 0 observed direct callers. Mnemonic profile: mov:33, call:12, push:8, je:8, jmp:7, cmp:5, movss:5, lea:4. Branch census: {"calls_direct": 12, "jumps_conditional": 12, "jumps_direct": 7, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xa1bb7 (FUN_00e81bb7), 0xe6a84 (FUN_00ec6a84), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xcfcfb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 114 instructions)
```asm
00eafcfb push ebp
00eafcfc mov ebp esp
00eafcfe push ecx
00eafcff push edi
00eafd00 mov edi ecx
00eafd02 cmp dword ptr [edi + 0x11c] 0x13
00eafd09 je 0xeafdf5
00eafd0f push ebx
00eafd10 push esi
00eafd11 lea esi [edi + 0x124]
00eafd17 mov ecx dword ptr [esi]
00eafd19 lea ebx [edi + 0xb4]
00eafd1f call 0xdeb37d
00eafd24 mov ecx dword ptr [edi + 0x14]
00eafd27 mov edx ebx
00eafd29 push esi
00eafd2a mov dword ptr [ebx] eax
00eafd2c call 0xe81bb7
00eafd31 cmp dword ptr [ebx] 0
00eafd34 pop ecx
00eafd35 jne 0xeafd46
00eafd37 mov dword ptr [edi + 0x12c] 0x13
00eafd41 jmp 0xeafdf3
00eafd46 mov eax dword ptr [edi + 0x14]
00eafd49 mov eax dword ptr [eax + 0x590]
00eafd4f cmp eax 2
00eafd52 je 0xeafd5e
00eafd54 test eax eax
00eafd56 je 0xeafd5e
00eafd58 mov byte ptr [ebp - 1] 1
00eafd5c jmp 0xeafd72
00eafd5e cmp byte ptr [edi + 0x152] 0
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
