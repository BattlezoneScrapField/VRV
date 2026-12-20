# IsFlying (0xd8a7d)

- Ticket: T-605
- RVA: `0xd8a7d` / VA: `0xeb8a7d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 44 bytes, decoded 44 bytes, 20 instructions
- Body SHA256: `33e8f23c3772cf4f388d247426b4c2aac47cf7c0ee91a80c095a9a87e7f5223b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd8a7d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd8a7d.txt`

<!-- procedure-contracts: 0xd8a7d -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:4, push:2, test:2, jne:2, jmp:2, and:2, pop:2, xor:1, call:1, shr:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb8a8e, 0xeb8aa6, 0xdeb37d, 0xeb8a9b, 0xeb8a8a

## Supported behavioral claims
A 20-instruction body over 44 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:2, test:2, jne:2, jmp:2, and:2, pop:2, xor:1, call:1, shr:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd8a7d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00eb8a7d push ebp
00eb8a7e mov ebp esp
00eb8a80 push esi
00eb8a81 mov esi dword ptr [ebp + 8]
00eb8a84 mov ecx dword ptr [esi]
00eb8a86 test ecx ecx
00eb8a88 jne 0xeb8a8e
00eb8a8a xor al al
00eb8a8c jmp 0xeb8aa6
00eb8a8e call 0xdeb37d
00eb8a93 test eax eax
00eb8a95 jne 0xeb8a9b
00eb8a97 and dword ptr [esi] eax
00eb8a99 jmp 0xeb8a8a
00eb8a9b mov eax dword ptr [eax + 0x2e8]
00eb8aa1 shr eax 0x11
00eb8aa4 and al 1
00eb8aa6 pop esi
00eb8aa7 pop ebp
00eb8aa8 ret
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
