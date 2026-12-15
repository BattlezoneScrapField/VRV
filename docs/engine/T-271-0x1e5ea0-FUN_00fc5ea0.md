# FUN_00fc5ea0 (0x1e5ea0)

- Ticket: T-271
- RVA: `0x1e5ea0` / VA: `0xfc5ea0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 135 bytes, decoded 135 bytes, 51 instructions
- Body SHA256: `bdd492eebab2080a17c9827c00c3bffa4bac4d508151999042653f58b02072f7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-271-0x1e5ea0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e5ea0.txt`

<!-- procedure-contracts: 0x1e5ea0 -->

## Observed static contract
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x1e74de (FUN_00fc74b5)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:15, push:8, xor:4, lea:4, pop:3, sub:2, test:2, jne:2, jmp:2, call:2, movzx:1, rep movsd:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0x123c034, 0xfc5ec8, 0xfc5f1b, 0x1133d6c, 0xfc5f0a, 0xfc5f00, 0xfc5f0c, 0xe52e4c

## Supported behavioral claims
This body a 51-instruction body over 135 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, push:8, xor:4, lea:4, pop:3, sub:2, test:2, jne:2. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1e74de (FUN_00fc74b5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e5ea0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 51 instructions)
```asm
00fc5ea0 push ebp
00fc5ea1 mov ebp esp
00fc5ea3 sub esp 0x570
00fc5ea9 mov eax dword ptr [0x123c034]
00fc5eae xor eax ebp
00fc5eb0 mov dword ptr [ebp - 4] eax
00fc5eb3 mov eax ecx
00fc5eb5 mov dword ptr [ebp - 0x570] eax
00fc5ebb movzx edx word ptr [eax + 0x1a]
00fc5ebf test dx dx
00fc5ec2 jne 0xfc5ec8
00fc5ec4 mov al 1
00fc5ec6 jmp 0xfc5f1b
00fc5ec8 push ebx
00fc5ec9 push esi
00fc5eca push edi
00fc5ecb lea ebx [eax + 0x1c]
00fc5ece mov ecx 0x158
00fc5ed3 mov esi ebx
00fc5ed5 lea edi [ebp - 0x56c]
00fc5edb rep movsd dword ptr es:[edi] dword ptr [esi]
00fc5edd push edx
00fc5ede lea eax [ebp - 0x56c]
00fc5ee4 push eax
00fc5ee5 lea eax [ebp - 8]
00fc5ee8 movsw word ptr es:[edi] word ptr [esi]
00fc5eea push eax
00fc5eeb mov esi 0x562
00fc5ef0 push ebx
00fc5ef1 mov dword ptr [ebp - 8] esi
00fc5ef4 call dword ptr [0x1133d6c]
00fc5efa test eax eax
```

## Acceptance
The per-RVA result in [acceptance-t271.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t271.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-271` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
