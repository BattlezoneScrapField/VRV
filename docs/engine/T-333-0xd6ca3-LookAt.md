# LookAt (0xd6ca3)

- Ticket: T-333
- RVA: `0xd6ca3` / VA: `0xeb6ca3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 30 instructions
- Body SHA256: `ee1bc0aff14bb55fb605383f0d9d276ac9c29ce65d82caa7b7c98df80666ba54`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd6ca3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6ca3.txt`

<!-- procedure-contracts: 0xd6ca3 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0x1553de (FUN_00f353de)
- Direct callers observed (1 total): 0xd6c8a (AllLookAt)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:4, call:3, and:3, test:2, je:2, pop:2, sub:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 10
- Image immediates referenced: 0xdeb37d, 0xeb6cee, 0xdeb37d, 0xeb6cee, 0xf353de

## Supported behavioral claims
This body a 30-instruction body over 79 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:4, call:3, and:3, test:2, je:2, pop:2, sub:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0x1553de (FUN_00f353de). Direct callers (sample): 0xd6c8a (AllLookAt). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6ca3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00eb6ca3 push ebp
00eb6ca4 mov ebp esp
00eb6ca6 mov ecx dword ptr [ebp + 8]
00eb6ca9 sub esp 0x1c
00eb6cac push esi
00eb6cad push edi
00eb6cae call 0xdeb37d
00eb6cb3 mov esi eax
00eb6cb5 test esi esi
00eb6cb7 je 0xeb6cee
00eb6cb9 mov edi dword ptr [ebp + 0xc]
00eb6cbc mov ecx edi
00eb6cbe call 0xdeb37d
00eb6cc3 test eax eax
00eb6cc5 je 0xeb6cee
00eb6cc7 mov eax dword ptr [ebp + 0x10]
00eb6cca mov ecx esi
00eb6ccc and dword ptr [ebp - 0xc] 0
00eb6cd0 and dword ptr [ebp - 0x10] 0
00eb6cd4 and dword ptr [ebp - 8] 0
00eb6cd8 mov dword ptr [ebp - 0x1c] eax
00eb6cdb lea eax [ebp - 0x1c]
00eb6cde push eax
00eb6cdf mov dword ptr [ebp - 0x18] 0x1c
00eb6ce6 mov dword ptr [ebp - 0x14] edi
00eb6ce9 call 0xf353de
00eb6cee pop edi
00eb6cef pop esi
00eb6cf0 leave
00eb6cf1 ret
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
