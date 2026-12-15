# List<RakNet::NatPunchthroughClient::AddrAndGuid> (0x2b560)

- Ticket: T-336
- RVA: `0x2b560` / VA: `0xe0b560`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 104 bytes, decoded 104 bytes, 44 instructions
- Body SHA256: `3c267f1d866ed2d94bf1c920e182d26779f964a50d511ab143400a6fe6aef34a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2b560.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2b560.txt`

<!-- procedure-contracts: 0x2b560 -->

## Observed static contract
- Direct callees observed: 0x2c477 (OP_NEW_ARRAY<RakNet::NatPunchthroughClient::AddrAndGuid>), 0x2c0f6 (FUN_00e0c0f6)
- Direct callers observed (1 total): 0x28587 (NatPunchthroughClient)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:8, add:4, pop:4, cmp:2, xor:2, call:2, jne:1, jmp:1, test:1, je:1, inc:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xe0b574, 0xe0b5ba, 0x11b400c, 0xe0c477, 0xe0b5b9, 0xe0c0f6, 0xe0b59a

## Supported behavioral claims
This body a 44-instruction body over 104 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, push:8, add:4, pop:4, cmp:2, xor:2, call:2, jne:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2c477 (OP_NEW_ARRAY<RakNet::NatPunchthroughClient::AddrAndGuid>), 0x2c0f6 (FUN_00e0c0f6). Direct callers (sample): 0x28587 (NatPunchthroughClient). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2b560; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 44 instructions)
```asm
00e0b560 push ebp
00e0b561 mov ebp esp
00e0b563 push esi
00e0b564 push edi
00e0b565 mov edi dword ptr [ebp + 8]
00e0b568 mov esi ecx
00e0b56a cmp dword ptr [edi + 4] 0
00e0b56e jne 0xe0b574
00e0b570 xor eax eax
00e0b572 jmp 0xe0b5ba
00e0b574 push ebx
00e0b575 push 0xa3
00e0b57a push 0x11b400c
00e0b57f push dword ptr [edi + 4]
00e0b582 call 0xe0c477
00e0b587 mov dword ptr [esi] eax
00e0b589 add esp 0xc
00e0b58c mov eax dword ptr [edi + 4]
00e0b58f xor ebx ebx
00e0b591 test eax eax
00e0b593 je 0xe0b5b9
00e0b595 mov edx ebx
00e0b597 mov dword ptr [ebp + 8] ebx
00e0b59a mov eax dword ptr [edi]
00e0b59c mov ecx dword ptr [esi]
00e0b59e add eax edx
00e0b5a0 push eax
00e0b5a1 add ecx edx
00e0b5a3 call 0xe0c0f6
00e0b5a8 mov edx dword ptr [ebp + 8]
00e0b5ab inc ebx
00e0b5ac mov eax dword ptr [edi + 4]
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
