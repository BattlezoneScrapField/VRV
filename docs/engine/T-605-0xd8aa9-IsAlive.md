# IsAlive (0xd8aa9)

- Ticket: T-605
- RVA: `0xd8aa9` / VA: `0xeb8aa9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 23 instructions
- Body SHA256: `893aeaefa0ea82b236f71d797de9a9b4587783aaa4dc5629c31bbcc8d37eb8b7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd8aa9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd8aa9.txt`

<!-- procedure-contracts: 0xd8aa9 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (2 total): 0x43948 (FUN_00e2389f), 0x28cb1d (FUN_0106cb04)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, je:3, push:2, test:2, cmp:2, pop:2, call:1, dec:1, ja:1, jmp:1, and:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb8adb, 0xdeb37d, 0xeb8ad8, 0xeb8ad4, 0xeb8ad8, 0xeb8add

## Supported behavioral claims
A 23-instruction body over 55 retained bytes with 2 observed direct callers. Mnemonic profile: mov:5, je:3, push:2, test:2, cmp:2, pop:2, call:1, dec:1, ja:1, jmp:1, and:1, xor:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): 0x43948 (FUN_00e2389f), 0x28cb1d (FUN_0106cb04). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd8aa9; no runtime behavior is claimed.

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
00eb8aa9 push ebp
00eb8aaa mov ebp esp
00eb8aac push esi
00eb8aad mov esi dword ptr [ebp + 8]
00eb8ab0 mov ecx dword ptr [esi]
00eb8ab2 test ecx ecx
00eb8ab4 je 0xeb8adb
00eb8ab6 call 0xdeb37d
00eb8abb test eax eax
00eb8abd je 0xeb8ad8
00eb8abf mov ecx dword ptr [eax + 0x2ec]
00eb8ac5 dec ecx
00eb8ac6 cmp ecx 1
00eb8ac9 ja 0xeb8ad4
00eb8acb cmp dword ptr [eax + 0x47c] 0
00eb8ad2 je 0xeb8ad8
00eb8ad4 mov al 1
00eb8ad6 jmp 0xeb8add
00eb8ad8 and dword ptr [esi] 0
00eb8adb xor al al
00eb8add pop esi
00eb8ade pop ebp
00eb8adf ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
