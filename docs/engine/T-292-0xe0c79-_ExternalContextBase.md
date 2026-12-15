# ~ExternalContextBase (0xe0c79)

- Ticket: T-292
- RVA: `0xe0c79` / VA: `0xec0c79`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 23 instructions
- Body SHA256: `0191e8a9aaaf9f9c132b010bd76cf06cfcb98ffe23acb89725ac4d598b617d31`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-292-0xe0c79.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe0c79.txt`

<!-- procedure-contracts: 0xe0c79 -->

## Observed static contract
- Direct callees observed: 0xe0cbe (FUN_00ec0cbe), 0xa163f (FUN_00e8163f)
- Direct callers observed (20 total): 0xfcf5 (FUN_00defcbf), 0x10f93 (FUN_00df0f8d), 0xa7f83 (FUN_00e87f4d), 0xa8dc6 (FUN_00e88d90), 0xac97b (~ExternalContextBase), 0xae222 (FUN_00e8e1ec), 0xb80c0 (FUN_00e9808a), 0xbd8a2 (FUN_00e9d86c)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111f000, 0x123c034, 0x118ef10, 0xec0cbe, 0xe8163f

## Supported behavioral claims
This body a 23-instruction body over 69 retained bytes with 20 observed direct callers. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xe0cbe (FUN_00ec0cbe), 0xa163f (FUN_00e8163f). Direct callers (sample): 0xfcf5 (FUN_00defcbf), 0x10f93 (FUN_00df0f8d), 0xa7f83 (FUN_00e87f4d), 0xa8dc6 (FUN_00e88d90), 0xac97b (~ExternalContextBase), 0xae222 (FUN_00e8e1ec). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe0c79; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00ec0c79 push ebp
00ec0c7a mov ebp esp
00ec0c7c push -1
00ec0c7e push 0x111f000
00ec0c83 mov eax dword ptr fs:[0]
00ec0c89 push eax
00ec0c8a push esi
00ec0c8b mov eax dword ptr [0x123c034]
00ec0c90 xor eax ebp
00ec0c92 push eax
00ec0c93 lea eax [ebp - 0xc]
00ec0c96 mov dword ptr fs:[0] eax
00ec0c9c mov esi ecx
00ec0c9e mov dword ptr [esi] 0x118ef10
00ec0ca4 call 0xec0cbe
00ec0ca9 mov ecx esi
00ec0cab call 0xe8163f
00ec0cb0 mov ecx dword ptr [ebp - 0xc]
00ec0cb3 mov dword ptr fs:[0] ecx
00ec0cba pop ecx
00ec0cbb pop esi
00ec0cbc leave
00ec0cbd ret
```

## Acceptance
The per-RVA result in [acceptance-t292.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t292.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-292` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
