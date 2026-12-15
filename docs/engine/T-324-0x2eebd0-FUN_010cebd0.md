# FUN_010cebd0 (0x2eebd0)

- Ticket: T-324
- RVA: `0x2eebd0` / VA: `0x10cebd0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 87 bytes, decoded 87 bytes, 31 instructions
- Body SHA256: `9ce796bea78a1767e7896a375f7245f4c2c3fb4bfbd1b53fb616dd2ba2ff5602`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-324-0x2eebd0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2eebd0.txt`

<!-- procedure-contracts: 0x2eebd0 -->

## Observed static contract
- Direct callees observed: 0x72ea4 (free), 0x7366c (`eh_vector_destructor_iterator')
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:11, mov:9, pop:3, call:2, xor:1, lea:1, test:1, je:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x112d00c, 0x123c034, 0x10cec08, 0xe52ea4, 0x10cea00, 0xe5366c

## Supported behavioral claims
This body a 31-instruction body over 87 retained bytes with 0 observed direct callers. Mnemonic profile: push:11, mov:9, pop:3, call:2, xor:1, lea:1, test:1, je:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72ea4 (free), 0x7366c (`eh_vector_destructor_iterator'). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2eebd0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 31 instructions)
```asm
010cebd0 push ebp
010cebd1 mov ebp esp
010cebd3 push -1
010cebd5 push 0x112d00c
010cebda mov eax dword ptr fs:[0]
010cebe0 push eax
010cebe1 push esi
010cebe2 mov eax dword ptr [0x123c034]
010cebe7 xor eax ebp
010cebe9 push eax
010cebea lea eax [ebp - 0xc]
010cebed mov dword ptr fs:[0] eax
010cebf3 mov esi ecx
010cebf5 mov eax dword ptr [esi + 0x300]
010cebfb test eax eax
010cebfd je 0x10cec08
010cebff push eax
010cec00 call 0xe52ea4
010cec05 add esp 4
010cec08 push 0x10cea00
010cec0d push 0x20
010cec0f push 0x18
010cec11 push esi
010cec12 call 0xe5366c
010cec17 mov ecx dword ptr [ebp - 0xc]
010cec1a mov dword ptr fs:[0] ecx
010cec21 pop ecx
010cec22 pop esi
010cec23 mov esp ebp
010cec25 pop ebp
010cec26 ret
```

## Acceptance
The per-RVA result in [acceptance-t324.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t324.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-324` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
