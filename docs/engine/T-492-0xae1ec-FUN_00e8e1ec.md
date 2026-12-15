# FUN_00e8e1ec (0xae1ec)

- Ticket: T-492
- RVA: `0xae1ec` / VA: `0xe8e1ec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 24 instructions
- Body SHA256: `7cc173b878546904ff9df9f0a9e4f791aec060684cb067b9b4e7c95926ce4e11`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-492-0xae1ec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xae1ec.txt`

<!-- procedure-contracts: 0xae1ec -->

## Observed static contract
- Direct callees observed: 0xe0cbe (FUN_00ec0cbe), 0xe0c79 (~ExternalContextBase)
- Direct callers observed (1 total): 0xd28e (FUN_00ded288)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111d1ac, 0x123c034, 0x1186cf8, 0xec0cbe, 0xec0c79

## Supported behavioral claims
A 24-instruction body over 73 retained bytes with 1 observed direct caller. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, and:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xe0cbe (FUN_00ec0cbe), 0xe0c79 (~ExternalContextBase). Direct callers (sample): 0xd28e (FUN_00ded288). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xae1ec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00e8e1ec push ebp
00e8e1ed mov ebp esp
00e8e1ef push -1
00e8e1f1 push 0x111d1ac
00e8e1f6 mov eax dword ptr fs:[0]
00e8e1fc push eax
00e8e1fd push esi
00e8e1fe mov eax dword ptr [0x123c034]
00e8e203 xor eax ebp
00e8e205 push eax
00e8e206 lea eax [ebp - 0xc]
00e8e209 mov dword ptr fs:[0] eax
00e8e20f mov esi ecx
00e8e211 mov dword ptr [esi] 0x1186cf8
00e8e217 call 0xec0cbe
00e8e21c and dword ptr [esi + 0x20] 0
00e8e220 mov ecx esi
00e8e222 call 0xec0c79
00e8e227 mov ecx dword ptr [ebp - 0xc]
00e8e22a mov dword ptr fs:[0] ecx
00e8e231 pop ecx
00e8e232 pop esi
00e8e233 leave
00e8e234 ret
```

## Acceptance
The per-RVA result in [acceptance-t492.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t492.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-492` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
