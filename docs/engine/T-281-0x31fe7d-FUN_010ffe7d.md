# FUN_010ffe7d (0x31fe7d)

- Ticket: T-281
- RVA: `0x31fe7d` / VA: `0x10ffe7d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 115 bytes, decoded 115 bytes, 45 instructions
- Body SHA256: `53edb823e488278962054ec09d6b054a8da07b6274a0812affeb9f3cd7a0ee65`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-281-0x31fe7d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31fe7d.txt`

<!-- procedure-contracts: 0x31fe7d -->

## Observed static contract
- Direct callees observed: 0x31fe7d (FUN_010ffe7d), 0x59554 (FUN_00e39554), 0x72e4c (__security_check_cookie)
- Direct callers observed (4 total): 0x3154ed (FUN_010f538a), 0x31674d (FUN_010f6689), 0x316854 (FUN_010f6689), 0x31fec4 (FUN_010ffe7d)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 5, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:12, xor:5, push:4, je:4, test:4, jmp:4, call:3, lea:2, sub:1, cmp:1, and:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0x123c034, 0x10ffedf, 0x10ffeb3, 0x10ffeb5, 0x10ffedb, 0x10ffec1, 0x10ffec3, 0x10ffe7d

## Supported behavioral claims
This body a 45-instruction body over 115 retained bytes with 4 observed direct callers. Mnemonic profile: mov:12, xor:5, push:4, je:4, test:4, jmp:4, call:3, lea:2. Branch census: {"calls_direct": 3, "jumps_conditional": 5, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x31fe7d (FUN_010ffe7d), 0x59554 (FUN_00e39554), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x3154ed (FUN_010f538a), 0x31674d (FUN_010f6689), 0x316854 (FUN_010f6689), 0x31fec4 (FUN_010ffe7d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x31fe7d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 45 instructions)
```asm
010ffe7d push ebp
010ffe7e mov ebp esp
010ffe80 sub esp 0x10
010ffe83 mov eax dword ptr [0x123c034]
010ffe88 xor eax ebp
010ffe8a mov dword ptr [ebp - 4] eax
010ffe8d push esi
010ffe8e mov esi dword ptr [ebp + 8]
010ffe91 cmp esi ecx
010ffe93 je 0x10ffedf
010ffe95 and dword ptr [ebp - 8] 0
010ffe99 lea eax [ecx + 0x17c]
010ffe9f mov dword ptr [ebp - 0x10] eax
010ffea2 mov eax dword ptr [ecx + 0x180]
010ffea8 mov dword ptr [ebp - 0xc] eax
010ffeab test eax eax
010ffead je 0x10ffeb3
010ffeaf mov ecx dword ptr [eax]
010ffeb1 jmp 0x10ffeb5
010ffeb3 xor ecx ecx
010ffeb5 test ecx ecx
010ffeb7 je 0x10ffedb
010ffeb9 test eax eax
010ffebb je 0x10ffec1
010ffebd mov ecx dword ptr [eax]
010ffebf jmp 0x10ffec3
010ffec1 xor ecx ecx
010ffec3 push esi
010ffec4 call 0x10ffe7d
010ffec9 test al al
010ffecb jne 0x10ffedf
010ffecd push ecx
```

## Acceptance
The per-RVA result in [acceptance-t281.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t281.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-281` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
