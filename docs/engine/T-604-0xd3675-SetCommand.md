# SetCommand (0xd3675)

- Ticket: T-604
- RVA: `0xd3675` / VA: `0xeb3675`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 94 bytes, decoded 94 bytes, 38 instructions
- Body SHA256: `ac850cf7b40819c01e8713d8d6de6200b976c67e5f9aaba07d0e39166b7452da`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3675.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3675.txt`

<!-- procedure-contracts: 0xd3675 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xa0d22 (FUN_00e80d22), 0x1553de (FUN_00f353de)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:14, push:4, call:3, je:3, lea:2, cmp:2, test:2, pop:2, sub:1, ja:1, xor:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 13
- Image immediates referenced: 0xeb36d0, 0xdeb37d, 0xeb36cf, 0xeb36a8, 0xeb36a8, 0xe80d22, 0xf353de

## Supported behavioral claims
A 38-instruction body over 94 retained bytes with 0 observed direct callers. Mnemonic profile: mov:14, push:4, call:3, je:3, lea:2, cmp:2, test:2, pop:2, sub:1, ja:1, xor:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xa0d22 (FUN_00e80d22), 0x1553de (FUN_00f353de). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd3675; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 38 instructions)
```asm
00eb3675 push ebp
00eb3676 mov ebp esp
00eb3678 sub esp 0x18
00eb367b push esi
00eb367c mov esi dword ptr [ebp + 0xc]
00eb367f lea eax [esi - 1]
00eb3682 cmp eax 0x34
00eb3685 ja 0xeb36d0
00eb3687 mov ecx dword ptr [ebp + 8]
00eb368a push edi
00eb368b call 0xdeb37d
00eb3690 mov edi eax
00eb3692 test edi edi
00eb3694 je 0xeb36cf
00eb3696 mov ecx dword ptr [ebp + 0x18]
00eb3699 xor eax eax
00eb369b test ecx ecx
00eb369d je 0xeb36a8
00eb369f cmp byte ptr [ecx] al
00eb36a1 je 0xeb36a8
00eb36a3 call 0xe80d22
00eb36a8 mov ecx dword ptr [ebp + 0x10]
00eb36ab and dword ptr [ebp - 8] 0
00eb36af mov dword ptr [ebp - 0xc] eax
00eb36b2 mov eax dword ptr [ebp + 0x1c]
00eb36b5 mov dword ptr [ebp - 0x18] ecx
00eb36b8 mov ecx dword ptr [ebp + 0x14]
00eb36bb mov dword ptr [ebp - 4] eax
00eb36be lea eax [ebp - 0x18]
00eb36c1 mov dword ptr [ebp - 0x10] ecx
00eb36c4 mov ecx edi
00eb36c6 push eax
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
