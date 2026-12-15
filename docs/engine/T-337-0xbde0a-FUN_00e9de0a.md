# FUN_00e9de0a (0xbde0a)

- Ticket: T-337
- RVA: `0xbde0a` / VA: `0xe9de0a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 227 bytes, decoded 227 bytes, 58 instructions
- Body SHA256: `2eef4064b10d25f63034020b711f60f6b9267561d670aed1e24fc17626b51b57`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xbde0a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbde0a.txt`

<!-- procedure-contracts: 0xbde0a -->

## Observed static contract
- Direct callees observed: 0x27fa00 (FUN_0105fa00), 0x271a12 (FUN_01051a12)
- Direct callers observed (1 total): 0xbea85 (FUN_00e9ea5d)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 6, "returns": 1}`
- Mnemonic profile: mov:21, push:5, cmp:4, je:4, xor:2, test:2, jne:2, shr:2, and:2, call:2, movss:2, pop:2
- SSE/FPU mnemonics: addss, divss, movss, mulss
- Stack memory operands: 3
- Image immediates referenced: 0xe9dee7, 0xe9dea2, 0x123d730, 0xe9de50, 0x123d72c, 0xe9de50, 0xe9dea2, 0x105fa00

## Supported behavioral claims
This body a 58-instruction body over 227 retained bytes with 1 observed direct callers. Mnemonic profile: mov:21, push:5, cmp:4, je:4, xor:2, test:2, jne:2, shr:2. Branch census: {"calls_direct": 2, "jumps_conditional": 6, "returns": 1}. Resolved callees (sample): 0x27fa00 (FUN_0105fa00), 0x271a12 (FUN_01051a12). Direct callers (sample): 0xbea85 (FUN_00e9ea5d). SSE/FPU mnemonics: addss, divss, movss, mulss. These are static observations from the retained linear decode of 0xbde0a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 58 instructions)
```asm
00e9de0a push ebp
00e9de0b mov ebp esp
00e9de0d push ecx
00e9de0e push ebx
00e9de0f push esi
00e9de10 mov esi ecx
00e9de12 xor ebx ebx
00e9de14 cmp dword ptr [esi + 0x934] ebx
00e9de1a je 0xe9dee7
00e9de20 mov edx dword ptr [esi + 0x938]
00e9de26 test edx edx
00e9de28 je 0xe9dea2
00e9de2a mov eax dword ptr [0x123d730]
00e9de2f cmp dword ptr [eax*4 + 0xb65b730] 4
00e9de37 jne 0xe9de50
00e9de39 mov ax word ptr [esi + 0x4a0]
00e9de40 mov cx word ptr [0x123d72c]
00e9de47 shr ax cl
00e9de4a test al 1
00e9de4c jne 0xe9de50
00e9de4e mov bl 1
00e9de50 mov ecx dword ptr [edx + 0x2e8]
00e9de56 mov eax ecx
00e9de58 shr eax 4
00e9de5b and al 1
00e9de5d mov byte ptr [ebp - 4] bl
00e9de60 cmp al bl
00e9de62 je 0xe9dea2
00e9de64 push dword ptr [ebp - 4]
00e9de67 movzx eax bl
00e9de6a and ecx 0xffffffef
00e9de6d shl eax 4
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
