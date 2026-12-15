# FUN_00edc56a (0xfc56a)

- Ticket: T-332
- RVA: `0xfc56a` / VA: `0xedc56a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 132 bytes, decoded 132 bytes, 48 instructions
- Body SHA256: `fd15373a39283049cdfd5e78dba0a1c4be0b2bf909545a6f68864a7de0a61cba`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xfc56a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfc56a.txt`

<!-- procedure-contracts: 0xfc56a -->

## Observed static contract
- Direct callees observed: 0x15f25 (FUN_00df5f25), 0x32dd81 (FUN_0110dd81), 0xf39ef (FUN_00ed39ef), 0xf3013 (FUN_00ed3013), 0xf224f (FUN_00ed224f), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0xfc3e4 (FUN_00edc370)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: push:9, mov:8, call:6, xor:5, cmp:3, pop:3, je:2, inc:2, lea:2, sub:1, or:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x123c034, 0x1247375, 0xedc5e2, 0x1246b5c, 0x1192c28, 0xdf5f25, 0x110dd81, 0xed39ef

## Supported behavioral claims
This body a 48-instruction body over 132 retained bytes with 1 observed direct callers. Mnemonic profile: push:9, mov:8, call:6, xor:5, cmp:3, pop:3, je:2, inc:2. Branch census: {"calls_direct": 6, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x15f25 (FUN_00df5f25), 0x32dd81 (FUN_0110dd81), 0xf39ef (FUN_00ed39ef), 0xf3013 (FUN_00ed3013), 0xf224f (FUN_00ed224f), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xfc3e4 (FUN_00edc370). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfc56a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 48 instructions)
```asm
00edc56a push ebp
00edc56b mov ebp esp
00edc56d sub esp 0x24
00edc570 mov eax dword ptr [0x123c034]
00edc575 xor eax ebp
00edc577 mov dword ptr [ebp - 4] eax
00edc57a cmp byte ptr [0x1247375] 0
00edc581 je 0xedc5e2
00edc583 or dword ptr [0x1246b5c] 0xffffffff
00edc58a push esi
00edc58b xor esi esi
00edc58d push edi
00edc58e inc esi
00edc58f push esi
00edc590 lea eax [ebp - 0x24]
00edc593 push 0x1192c28
00edc598 push eax
00edc599 call 0xdf5f25
00edc59e lea eax [ebp - 0x24]
00edc5a1 push 0
00edc5a3 push eax
00edc5a4 call 0x110dd81
00edc5a9 add esp 0x14
00edc5ac mov edi eax
00edc5ae xor edx edx
00edc5b0 mov ecx edi
00edc5b2 call 0xed39ef
00edc5b7 test eax eax
00edc5b9 je 0xedc5cc
00edc5bb push ecx
00edc5bc xor edx edx
00edc5be mov dword ptr [0x1246b5c] esi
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
