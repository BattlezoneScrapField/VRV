# FUN_010abca0 (0x2cbca0)

- Ticket: T-291
- RVA: `0x2cbca0` / VA: `0x10abca0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 296 bytes, decoded 296 bytes, 81 instructions
- Body SHA256: `fe8a05f404cc418895e0d7cb92999723b8a4e497c3140aacdd24361f2ed178a2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-291-0x2cbca0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2cbca0.txt`

<!-- procedure-contracts: 0x2cbca0 -->

## Observed static contract
- Direct callees observed: 0x2c9dd0 (FUN_010a9dd0), 0x4ee10 (FUN_00e2ee10), 0x301bc0 (FUN_010e1bc0), 0x4ee10 (FUN_00e2ee10), 0x4ee10 (FUN_00e2ee10), 0x2b7040 (FUN_01097040)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "calls_indirect": 2, "jumps_conditional": 10, "returns": 1}`
- Mnemonic profile: mov:28, push:11, je:10, test:8, call:8, lea:4, pop:4, and:3, cmp:2, xor:1, inc:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x112c280, 0x123c034, 0x11ccdfc, 0x10abce1, 0x10a9dd0, 0x10abcf0, 0x10abd3c, 0x1258980

## Supported behavioral claims
This body a 81-instruction body over 296 retained bytes with 0 observed direct callers. Mnemonic profile: mov:28, push:11, je:10, test:8, call:8, lea:4, pop:4, and:3. Branch census: {"calls_direct": 6, "calls_indirect": 2, "jumps_conditional": 10, "returns": 1}. Resolved callees (sample): 0x2c9dd0 (FUN_010a9dd0), 0x4ee10 (FUN_00e2ee10), 0x301bc0 (FUN_010e1bc0), 0x4ee10 (FUN_00e2ee10), 0x4ee10 (FUN_00e2ee10), 0x2b7040 (FUN_01097040). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2cbca0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 81 instructions)
```asm
010abca0 push ebp
010abca1 mov ebp esp
010abca3 push -1
010abca5 push 0x112c280
010abcaa mov eax dword ptr fs:[0]
010abcb0 push eax
010abcb1 push esi
010abcb2 push edi
010abcb3 mov eax dword ptr [0x123c034]
010abcb8 xor eax ebp
010abcba push eax
010abcbb lea eax [ebp - 0xc]
010abcbe mov dword ptr fs:[0] eax
010abcc4 mov esi ecx
010abcc6 mov eax dword ptr [esi + 0x248]
010abccc mov dword ptr [esi] 0x11ccdfc
010abcd2 test al 4
010abcd4 je 0x10abce1
010abcd6 call 0x10a9dd0
010abcdb mov eax dword ptr [esi + 0x248]
010abce1 cmp byte ptr [0x13dc250] 0
010abce8 je 0x10abcf0
010abcea inc dword ptr [0x13dc344]
010abcf0 test al 8
010abcf2 je 0x10abd3c
010abcf4 lea eax [esi + 0x150]
010abcfa mov ecx 0x1258980
010abcff push eax
010abd00 call 0xe2ee10
010abd05 mov edx dword ptr [esi + 0x248]
010abd0b and edx 0xfffffff7
010abd0e cmp dword ptr [0x13dc358] 0
```

## Acceptance
The per-RVA result in [acceptance-t291.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t291.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-291` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
