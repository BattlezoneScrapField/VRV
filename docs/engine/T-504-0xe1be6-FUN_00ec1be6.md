# FUN_00ec1be6 (0xe1be6)

- Ticket: T-504
- RVA: `0xe1be6` / VA: `0xec1be6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 137 bytes, decoded 137 bytes, 46 instructions
- Body SHA256: `54de8edaa829dfb4b9cf5c9751aa60c17f84feb0f7d103599f3011f8c6a37645`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-504-0xe1be6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe1be6.txt`

<!-- procedure-contracts: 0xe1be6 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (8 total): 0xb7ec7 (FUN_00e97eac), 0xbd6a9 (FUN_00e9d68e), 0xbf83b (FUN_00e9f832), 0xbfdc5 (FUN_00e9fdbc), 0xd0e8c (FUN_00eb0e7d), 0xd1cc4 (FUN_00eb1cb5), 0xdceb9 (FUN_00ebce99), 0xed34e (FUN_00ecd333)
- Branch census: `{"jumps_conditional": 9, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:19, cmp:6, je:6, jmp:3, sub:3, push:1, xor:1, jg:1, add:1, ja:1, setl:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xec1c4c, 0xec1c5b, 0xec1c25, 0xec1c0e, 0xec1c0e, 0xec1c67, 0xec1c5b, 0xec1c64

## Supported behavioral claims
A 46-instruction body over 137 retained bytes with 8 observed direct callers. Mnemonic profile: mov:19, cmp:6, je:6, jmp:3, sub:3, push:1, xor:1, jg:1, add:1, ja:1, setl:1, jne:1. Branch census: {"jumps_conditional": 9, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xb7ec7 (FUN_00e97eac), 0xbd6a9 (FUN_00e9d68e), 0xbf83b (FUN_00e9f832), 0xbfdc5 (FUN_00e9fdbc), 0xd0e8c (FUN_00eb0e7d), 0xd1cc4 (FUN_00eb1cb5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe1be6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 46 instructions)
```asm
00ec1be6 mov edx ecx
00ec1be8 push ebx
00ec1be9 xor ebx ebx
00ec1beb mov eax dword ptr [edx + 0x24]
00ec1bee cmp eax 9
00ec1bf1 jg 0xec1c4c
00ec1bf3 je 0xec1c5b
00ec1bf5 cmp eax 4
00ec1bf8 je 0xec1c25
00ec1bfa cmp eax 5
00ec1bfd je 0xec1c0e
00ec1bff cmp eax 6
00ec1c02 je 0xec1c0e
00ec1c04 add eax -7
00ec1c07 cmp eax 1
00ec1c0a ja 0xec1c67
00ec1c0c jmp 0xec1c5b
00ec1c0e mov ecx dword ptr [edx + 0x34]
00ec1c11 mov eax dword ptr [ecx + 0x448]
00ec1c17 mov dword ptr [edx + 0x40] eax
00ec1c1a mov eax dword ptr [ecx + 0x444]
00ec1c20 mov byte ptr [edx + 0x44] bl
00ec1c23 jmp 0xec1c64
00ec1c25 mov ecx dword ptr [edx + 0x34]
00ec1c28 mov eax dword ptr [ecx + 0x448]
00ec1c2e mov dword ptr [edx + 0x40] eax
00ec1c31 mov eax dword ptr [ecx + 0x444]
00ec1c37 mov dword ptr [edx + 0x3c] eax
00ec1c3a cmp dword ptr [ecx + 0x450] 2
00ec1c41 mov byte ptr [edx + 0x44] bl
00ec1c44 setl al
00ec1c47 mov byte ptr [edx + 0x45] al
```

## Acceptance
The per-RVA result in [acceptance-t504.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t504.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-504` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
