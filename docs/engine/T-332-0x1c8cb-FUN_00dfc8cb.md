# FUN_00dfc8cb (0x1c8cb)

- Ticket: T-332
- RVA: `0x1c8cb` / VA: `0xdfc8cb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 119 bytes, decoded 119 bytes, 54 instructions
- Body SHA256: `71777c2a96dd9be33d0988e889acf41cb783af63262f00f3a1e36cb899590eab`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x1c8cb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c8cb.txt`

<!-- procedure-contracts: 0x1c8cb -->

## Observed static contract
- Direct callees observed: 0xb26e (FUN_00deb26e), 0xb26e (FUN_00deb26e), 0xb26e (FUN_00deb26e), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (5 total): 0x14f316 (FUN_00f2f2da), 0x14f38c (FUN_00f2f2da), 0x14f3a2 (FUN_00f2f2da), 0x14f3b8 (FUN_00f2f2da), 0x14f440 (FUN_00f2f2da)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:16, push:10, pop:10, call:4, je:3, sub:3, and:3, test:2, xor:1, cmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdfc8f2, 0xdeb26e, 0xdfc913, 0xdeb26e, 0xdfc931, 0xdeb26e, 0xe52e8d

## Supported behavioral claims
This body a 54-instruction body over 119 retained bytes with 5 observed direct callers. Mnemonic profile: mov:16, push:10, pop:10, call:4, je:3, sub:3, and:3, test:2. Branch census: {"calls_direct": 4, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0xb26e (FUN_00deb26e), 0xb26e (FUN_00deb26e), 0xb26e (FUN_00deb26e), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x14f316 (FUN_00f2f2da), 0x14f38c (FUN_00f2f2da), 0x14f3a2 (FUN_00f2f2da), 0x14f3b8 (FUN_00f2f2da), 0x14f440 (FUN_00f2f2da). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c8cb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 54 instructions)
```asm
00dfc8cb push esi
00dfc8cc mov esi ecx
00dfc8ce push edi
00dfc8cf xor edi edi
00dfc8d1 mov ecx dword ptr [esi + 0x18]
00dfc8d4 test ecx ecx
00dfc8d6 je 0xdfc8f2
00dfc8d8 mov eax dword ptr [esi + 0x20]
00dfc8db sub eax ecx
00dfc8dd and eax 0xfffffff8
00dfc8e0 push eax
00dfc8e1 push ecx
00dfc8e2 call 0xdeb26e
00dfc8e7 mov dword ptr [esi + 0x18] edi
00dfc8ea pop ecx
00dfc8eb mov dword ptr [esi + 0x1c] edi
00dfc8ee pop ecx
00dfc8ef mov dword ptr [esi + 0x20] edi
00dfc8f2 mov ecx dword ptr [esi + 0xc]
00dfc8f5 test ecx ecx
00dfc8f7 je 0xdfc913
00dfc8f9 mov eax dword ptr [esi + 0x14]
00dfc8fc sub eax ecx
00dfc8fe and eax 0xfffffff8
00dfc901 push eax
00dfc902 push ecx
00dfc903 call 0xdeb26e
00dfc908 mov dword ptr [esi + 0xc] edi
00dfc90b pop ecx
00dfc90c mov dword ptr [esi + 0x10] edi
00dfc90f pop ecx
00dfc910 mov dword ptr [esi + 0x14] edi
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
