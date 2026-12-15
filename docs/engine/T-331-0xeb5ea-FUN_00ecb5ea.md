# FUN_00ecb5ea (0xeb5ea)

- Ticket: T-331
- RVA: `0xeb5ea` / VA: `0xecb5ea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 24 instructions
- Body SHA256: `6e839e8cfb61fc9795313ce32797fc3c69b3df942170fd0d06066496d4116d55`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xeb5ea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeb5ea.txt`

<!-- procedure-contracts: 0xeb5ea -->

## Observed static contract
- Direct callees observed: 0xe0cbe (FUN_00ec0cbe), 0xed394 (FUN_00ecd394)
- Direct callers observed (1 total): 0x11cd5 (FUN_00df1ccf)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111f4da, 0x123c034, 0x118fdd0, 0xec0cbe, 0xecd394

## Supported behavioral claims
This body a 24-instruction body over 73 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, and:1, leave:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xe0cbe (FUN_00ec0cbe), 0xed394 (FUN_00ecd394). Direct callers (sample): 0x11cd5 (FUN_00df1ccf). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeb5ea; no runtime behavior is claimed.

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
00ecb5ea push ebp
00ecb5eb mov ebp esp
00ecb5ed push -1
00ecb5ef push 0x111f4da
00ecb5f4 mov eax dword ptr fs:[0]
00ecb5fa push eax
00ecb5fb push esi
00ecb5fc mov eax dword ptr [0x123c034]
00ecb601 xor eax ebp
00ecb603 push eax
00ecb604 lea eax [ebp - 0xc]
00ecb607 mov dword ptr fs:[0] eax
00ecb60d mov esi ecx
00ecb60f mov dword ptr [esi] 0x118fdd0
00ecb615 call 0xec0cbe
00ecb61a and dword ptr [esi + 0x20] 0
00ecb61e mov ecx esi
00ecb620 call 0xecd394
00ecb625 mov ecx dword ptr [ebp - 0xc]
00ecb628 mov dword ptr fs:[0] ecx
00ecb62f pop ecx
00ecb630 pop esi
00ecb631 leave
00ecb632 ret
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
