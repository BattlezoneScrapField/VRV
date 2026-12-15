# GetIn (0xd6e23)

- Ticket: T-331
- RVA: `0xd6e23` / VA: `0xeb6e23`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 152 bytes, decoded 152 bytes, 50 instructions
- Body SHA256: `d46a85447104a5bfa0b74cc45e17d96e620e4ca5ea029959cdc83d7fcb1e02b7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xd6e23.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6e23.txt`

<!-- procedure-contracts: 0xd6e23 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0x32c613 (FUN_0110c613), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xa126f (FUN_00e8126f), 0x1553de (FUN_00f353de)
- Direct callers observed (1 total): 0x128b86 (FUN_00f08a68)
- Branch census: `{"calls_direct": 9, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:19, call:9, push:6, test:3, je:3, and:3, lea:2, xor:1, pop:1, rep stosd:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 15
- Image immediates referenced: 0x111eab0, 0xe539f5, 0xdeb37d, 0xeb6eb5, 0xdeb37d, 0xeb6eb5, 0x110c613, 0xeb6ea3

## Supported behavioral claims
This body a 50-instruction body over 152 retained bytes with 1 observed direct callers. Mnemonic profile: mov:19, call:9, push:6, test:3, je:3, and:3, lea:2, xor:1. Branch census: {"calls_direct": 9, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0x32c613 (FUN_0110c613), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0x128b86 (FUN_00f08a68). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6e23; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 50 instructions)
```asm
00eb6e23 push 0x20
00eb6e25 mov eax 0x111eab0
00eb6e2a call 0xe539f5
00eb6e2f mov ecx dword ptr [ebp + 8]
00eb6e32 call 0xdeb37d
00eb6e37 mov ebx eax
00eb6e39 test ebx ebx
00eb6e3b je 0xeb6eb5
00eb6e3d mov esi dword ptr [ebp + 0xc]
00eb6e40 mov ecx esi
00eb6e42 call 0xdeb37d
00eb6e47 mov dword ptr [ebp - 0x10] eax
00eb6e4a test eax eax
00eb6e4c je 0xeb6eb5
00eb6e4e mov ecx dword ptr [ebp + 0x10]
00eb6e51 and dword ptr [ebp - 0x1c] 0
00eb6e55 mov dword ptr [ebp - 0x2c] ecx
00eb6e58 mov ecx 0x1496cd8
00eb6e5d push 0x18
00eb6e5f mov dword ptr [ebp - 0x28] 0x1a
00eb6e66 mov dword ptr [ebp - 0x24] esi
00eb6e69 call 0x110c613
00eb6e6e mov edx eax
00eb6e70 mov dword ptr [ebp - 0x14] edx
00eb6e73 and dword ptr [ebp - 4] 0
00eb6e77 xor eax eax
00eb6e79 test edx edx
00eb6e7b je 0xeb6ea3
00eb6e7d push 6
00eb6e7f pop ecx
00eb6e80 mov edi edx
00eb6e82 rep stosd dword ptr es:[edi] eax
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
