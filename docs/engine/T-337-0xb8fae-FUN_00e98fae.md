# FUN_00e98fae (0xb8fae)

- Ticket: T-337
- RVA: `0xb8fae` / VA: `0xe98fae`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 313 bytes, decoded 313 bytes, 80 instructions
- Body SHA256: `5ce861e9bac70f1494a04b78e10fadd3785a613224de7e6ee5e49a30a6b05a47`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xb8fae.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb8fae.txt`

<!-- procedure-contracts: 0xb8fae -->

## Observed static contract
- Direct callees observed: 0x27fa00 (FUN_0105fa00), 0x271a12 (FUN_01051a12), 0x2b7b00 (FUN_01097b00), 0x27fa70 (FUN_0105fa70)
- Direct callers observed (1 total): 0xbae55 (FUN_00e9ae37)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:25, push:10, and:6, cmp:5, je:5, call:4, pop:3, test:2, jne:2, shr:2, xor:2, movss:2
- SSE/FPU mnemonics: addss, divss, movss, mulss
- Stack memory operands: 8
- Image immediates referenced: 0xe990e1, 0xe99053, 0x123d730, 0xe98ffe, 0x123d72c, 0xe98ffe, 0xe99000, 0xe99052

## Supported behavioral claims
This body a 80-instruction body over 313 retained bytes with 1 observed direct callers. Mnemonic profile: mov:25, push:10, and:6, cmp:5, je:5, call:4, pop:3, test:2. Branch census: {"calls_direct": 4, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x27fa00 (FUN_0105fa00), 0x271a12 (FUN_01051a12), 0x2b7b00 (FUN_01097b00), 0x27fa70 (FUN_0105fa70). Direct callers (sample): 0xbae55 (FUN_00e9ae37). SSE/FPU mnemonics: addss, divss, movss, mulss. These are static observations from the retained linear decode of 0xb8fae; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 80 instructions)
```asm
00e98fae push ebp
00e98faf mov ebp esp
00e98fb1 sub esp 0x1c
00e98fb4 push esi
00e98fb5 mov esi ecx
00e98fb7 push edi
00e98fb8 cmp dword ptr [esi + 0xa70] 0
00e98fbf mov edi dword ptr [esi + 0x478]
00e98fc5 je 0xe990e1
00e98fcb mov edx dword ptr [esi + 0xa74]
00e98fd1 test edx edx
00e98fd3 je 0xe99053
00e98fd5 mov eax dword ptr [0x123d730]
00e98fda push ebx
00e98fdb cmp dword ptr [eax*4 + 0xb65b730] 4
00e98fe3 jne 0xe98ffe
00e98fe5 mov ax word ptr [esi + 0x4a0]
00e98fec mov cx word ptr [0x123d72c]
00e98ff3 shr ax cl
00e98ff6 test al 1
00e98ff8 jne 0xe98ffe
00e98ffa mov bl 1
00e98ffc jmp 0xe99000
00e98ffe xor bl bl
00e99000 mov ecx dword ptr [edx + 0x2e8]
00e99006 mov eax ecx
00e99008 shr eax 4
00e9900b and al 1
00e9900d mov byte ptr [ebp - 4] bl
00e99010 cmp al bl
00e99012 je 0xe99052
00e99014 push dword ptr [ebp - 4]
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
