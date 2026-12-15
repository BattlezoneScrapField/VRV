# FUN_00e9f8ef (0xbf8ef)

- Ticket: T-337
- RVA: `0xbf8ef` / VA: `0xe9f8ef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 24 instructions
- Body SHA256: `7cc189e93197a4f955f6bcb29ee39d4a8b7ad74fac176500e63928cef2ec2ee1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xbf8ef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbf8ef.txt`

<!-- procedure-contracts: 0xbf8ef -->

## Observed static contract
- Direct callees observed: 0xe0cbe (FUN_00ec0cbe), 0xe0c79 (~ExternalContextBase)
- Direct callers observed (3 total): 0xebbe (FUN_00deebb8), 0xebe0 (FUN_00deebda), 0xec15 (FUN_00deec0f)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111db02, 0x123c034, 0x1189478, 0xec0cbe, 0xec0c79

## Supported behavioral claims
This body a 24-instruction body over 73 retained bytes with 3 observed direct callers. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, and:1, leave:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xe0cbe (FUN_00ec0cbe), 0xe0c79 (~ExternalContextBase). Direct callers (sample): 0xebbe (FUN_00deebb8), 0xebe0 (FUN_00deebda), 0xec15 (FUN_00deec0f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbf8ef; no runtime behavior is claimed.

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
00e9f8ef push ebp
00e9f8f0 mov ebp esp
00e9f8f2 push -1
00e9f8f4 push 0x111db02
00e9f8f9 mov eax dword ptr fs:[0]
00e9f8ff push eax
00e9f900 push esi
00e9f901 mov eax dword ptr [0x123c034]
00e9f906 xor eax ebp
00e9f908 push eax
00e9f909 lea eax [ebp - 0xc]
00e9f90c mov dword ptr fs:[0] eax
00e9f912 mov esi ecx
00e9f914 mov dword ptr [esi] 0x1189478
00e9f91a call 0xec0cbe
00e9f91f and dword ptr [esi + 0x20] 0
00e9f923 mov ecx esi
00e9f925 call 0xec0c79
00e9f92a mov ecx dword ptr [ebp - 0xc]
00e9f92d mov dword ptr fs:[0] ecx
00e9f934 pop ecx
00e9f935 pop esi
00e9f936 leave
00e9f937 ret
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
