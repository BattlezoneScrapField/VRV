# FUN_00f5ac8f (0x17ac8f)

- Ticket: T-338
- RVA: `0x17ac8f` / VA: `0xf5ac8f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 51 bytes, decoded 51 bytes, 18 instructions
- Body SHA256: `25fa484919238df332b8ec9e7f5f25743e3fb0da89cda87c7681e56f2542abd4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x17ac8f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17ac8f.txt`

<!-- procedure-contracts: 0x17ac8f -->

## Observed static contract
- Direct callees observed: 0xa4fe7 (FUN_00e84fe7)
- Direct callers observed (1 total): 0x17abc2 (FUN_00f5aa99)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:4, push:3, lea:1, call:1, test:1, je:1, movss:1, comiss:1, ja:1, xor:1, pop:1, leave:1
- SSE/FPU mnemonics: comiss, movss
- Stack memory operands: 3
- Image immediates referenced: 0xe84fe7, 0xf5acbd, 0xf5acbf

## Supported behavioral claims
This body a 18-instruction body over 51 retained bytes with 1 observed direct callers. Mnemonic profile: mov:4, push:3, lea:1, call:1, test:1, je:1, movss:1, comiss:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xa4fe7 (FUN_00e84fe7). Direct callers (sample): 0x17abc2 (FUN_00f5aa99). SSE/FPU mnemonics: comiss, movss. These are static observations from the retained linear decode of 0x17ac8f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00f5ac8f push ebp
00f5ac90 mov ebp esp
00f5ac92 push ecx
00f5ac93 push esi
00f5ac94 lea edx [ebp - 4]
00f5ac97 mov dword ptr [ebp - 4] 0x7f7fffff
00f5ac9e mov esi ecx
00f5aca0 call 0xe84fe7
00f5aca5 test eax eax
00f5aca7 je 0xf5acbd
00f5aca9 mov ecx dword ptr [esi + 0x478]
00f5acaf movss xmm0 dword ptr [ecx + 0x460c]
00f5acb7 comiss xmm0 dword ptr [ebp - 4]
00f5acbb ja 0xf5acbf
00f5acbd xor eax eax
00f5acbf pop esi
00f5acc0 leave
00f5acc1 ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
