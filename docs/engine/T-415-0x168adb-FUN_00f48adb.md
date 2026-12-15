# FUN_00f48adb (0x168adb)

- Ticket: T-415
- RVA: `0x168adb` / VA: `0xf48adb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 66 bytes, decoded 66 bytes, 27 instructions
- Body SHA256: `8dd128e946eb2d7f766cdec43a7f9736903a48c6c07725b227a33ff86deea91e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-415-0x168adb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x168adb.txt`

<!-- procedure-contracts: 0x168adb -->

## Observed static contract
- Direct callees observed: 0x131d2d (FUN_00f11d2d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: push:10, mov:8, call:3, pop:3, lea:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x119ee8c, 0x119ee98, 0xf11d2d

## Supported behavioral claims
This body a 27-instruction body over 66 retained bytes with 0 observed direct callers. Mnemonic profile: push:10, mov:8, call:3, pop:3, lea:2, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0x131d2d (FUN_00f11d2d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x168adb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00f48adb push ebp
00f48adc mov ebp esp
00f48ade push esi
00f48adf mov esi dword ptr [ebp + 8]
00f48ae2 push edi
00f48ae3 mov edi ecx
00f48ae5 mov ecx esi
00f48ae7 push 0x119ee8c
00f48aec mov edx dword ptr [esi]
00f48aee push 4
00f48af0 lea eax [edi + 0x808]
00f48af6 push eax
00f48af7 call dword ptr [edx + 0x3c]
00f48afa mov edx dword ptr [esi]
00f48afc lea eax [edi + 0x80c]
00f48b02 push 0x119ee98
00f48b07 push 4
00f48b09 push eax
00f48b0a mov ecx esi
00f48b0c call dword ptr [edx + 0x30]
00f48b0f push esi
00f48b10 mov ecx edi
00f48b12 call 0xf11d2d
00f48b17 pop edi
00f48b18 pop esi
00f48b19 pop ebp
00f48b1a ret 4
```

## Acceptance
The per-RVA result in [acceptance-t415.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t415.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-415` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
