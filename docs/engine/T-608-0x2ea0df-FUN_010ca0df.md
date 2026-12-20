# FUN_010ca0df (0x2ea0df)

- Ticket: T-608
- RVA: `0x2ea0df` / VA: `0x10ca0df`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 916 bytes, decoded 916 bytes, 219 instructions
- Body SHA256: `8d3db6fbdcb46bd550b889542c2d5036bfb6ee8226d6f1d1d5769f3f8f761578`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-608-0x2ea0df.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2ea0df.txt`

<!-- procedure-contracts: 0x2ea0df -->

## Observed static contract
- Direct callees observed: 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x72e4c (__security_check_cookie), 0x32f78a (FUN_0110f78a)
- Direct callers observed (4 total): 0x2e9c0a (FUN_010c9af5), 0x2e9db3 (FUN_010c9ca5), 0x2e9f23 (FUN_010c9dfb), 0x2ea093 (FUN_010c9f6f)
- Branch census: `{"calls_direct": 12, "calls_indirect": 5, "jumps_conditional": 16, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:74, push:35, lea:19, call:17, add:15, cmp:11, je:6, inc:6, test:4, jb:4, pop:4, sub:3
- SSE/FPU mnemonics: none
- Stack memory operands: 66
- Image immediates referenced: 0x123c034, 0x113336c, 0xe327a6, 0x10ca412, 0x10ca3bf, 0x10ca177, 0x113336c, 0xe327a6

## Supported behavioral claims
A 219-instruction body over 916 retained bytes with 4 observed direct callers. Mnemonic profile: mov:74, push:35, lea:19, call:17, add:15, cmp:11, je:6, inc:6, test:4, jb:4, pop:4, sub:3. Branch census: {"calls_direct": 12, "calls_indirect": 5, "jumps_conditional": 16, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6). Direct callers (sample): 0x2e9c0a (FUN_010c9af5), 0x2e9db3 (FUN_010c9ca5), 0x2e9f23 (FUN_010c9dfb), 0x2ea093 (FUN_010c9f6f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2ea0df; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 219 instructions)
```asm
010ca0df push ebp
010ca0e0 mov ebp esp
010ca0e2 sub esp 0x438
010ca0e8 mov eax dword ptr [0x123c034]
010ca0ed xor eax ebp
010ca0ef mov dword ptr [ebp - 8] eax
010ca0f2 push ebx
010ca0f3 push esi
010ca0f4 mov eax ecx
010ca0f6 mov esi edx
010ca0f8 push edi
010ca0f9 lea ecx [ebp - 0x410]
010ca0ff mov dword ptr [ebp - 0x420] eax
010ca105 push ecx
010ca106 mov ecx eax
010ca108 call dword ptr [0x113336c]
010ca10e lea edx [ebp - 0x415]
010ca114 mov ecx eax
010ca116 call 0xe327a6
010ca11b mov ebx dword ptr [esi + 0xc]
010ca11e mov edi dword ptr [ebp - 0x410]
010ca124 mov dword ptr [ebp - 0x430] ebx
010ca12a lea eax [ebx + edi]
010ca12d cmp eax 0xea60
010ca132 ja 0x10ca412
010ca138 and dword ptr [ebp - 0x424] 0
010ca13f mov eax edi
010ca141 mov dword ptr [ebp - 0x434] eax
010ca147 test eax eax
010ca149 je 0x10ca3bf
010ca14f cmp byte ptr [ebp + 8] 0
010ca153 mov edi dword ptr [ebp - 0x420]
```

## Acceptance
The per-RVA result in [acceptance-t608.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t608.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-608` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
