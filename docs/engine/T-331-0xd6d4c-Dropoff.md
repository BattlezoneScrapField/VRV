# Dropoff (0xd6d4c)

- Ticket: T-331
- RVA: `0xd6d4c` / VA: `0xeb6d4c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 153 bytes, decoded 153 bytes, 51 instructions
- Body SHA256: `6bca11b4906a9e3b9b15bb0586582dfbb08bc51a60718154f900371c61bd2da9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xd6d4c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6d4c.txt`

<!-- procedure-contracts: 0xd6d4c -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xb37d (FUN_00deb37d), 0x32c613 (FUN_0110c613), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xa126f (FUN_00e8126f), 0xa0d22 (FUN_00e80d22), 0x1553de (FUN_00f353de)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 9, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:16, call:9, push:6, test:4, and:4, je:3, lea:2, jne:1, xor:1, pop:1, rep stosd:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 13
- Image immediates referenced: 0x111ea8d, 0xe539f5, 0xdeb37d, 0xeb6ddf, 0xeb6daf, 0x110c613, 0xeb6db8, 0xdeabb1

## Supported behavioral claims
This body a 51-instruction body over 153 retained bytes with 0 observed direct callers. Mnemonic profile: mov:16, call:9, push:6, test:4, and:4, je:3, lea:2, jne:1. Branch census: {"calls_direct": 9, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xb37d (FUN_00deb37d), 0x32c613 (FUN_0110c613), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xa126f (FUN_00e8126f). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6d4c; no runtime behavior is claimed.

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
00eb6d4c push 0x1c
00eb6d4e mov eax 0x111ea8d
00eb6d53 call 0xe539f5
00eb6d58 mov ecx dword ptr [ebp + 8]
00eb6d5b call 0xdeb37d
00eb6d60 mov ebx eax
00eb6d62 test ebx ebx
00eb6d64 je 0xeb6ddf
00eb6d66 mov ecx dword ptr [ebp + 0xc]
00eb6d69 test ecx ecx
00eb6d6b jne 0xeb6daf
00eb6d6d push 0x18
00eb6d6f mov ecx 0x1496cd8
00eb6d74 call 0x110c613
00eb6d79 mov edx eax
00eb6d7b mov dword ptr [ebp - 0x10] edx
00eb6d7e and dword ptr [ebp - 4] 0
00eb6d82 xor eax eax
00eb6d84 test edx edx
00eb6d86 je 0xeb6db8
00eb6d88 push 6
00eb6d8a pop ecx
00eb6d8b mov edi edx
00eb6d8d rep stosd dword ptr es:[edi] eax
00eb6d8f mov ecx ebx
00eb6d91 call 0xdeabb1
00eb6d96 mov ecx ebx
00eb6d98 lea esi [eax + 0x30]
00eb6d9b call 0xdeabb1
00eb6da0 mov ecx dword ptr [ebp - 0x10]
00eb6da3 add eax 0x30
00eb6da6 push esi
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
