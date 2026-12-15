# FUN_00deee50 (0xee50)

- Ticket: T-331
- RVA: `0xee50` / VA: `0xdeee50`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 157 bytes, decoded 157 bytes, 58 instructions
- Body SHA256: `7ac0f3a31902a6f42b50427b149a13542ff1aa6f8b0dbfc878bb70bbc83776ca`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xee50.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xee50.txt`

<!-- procedure-contracts: 0xee50 -->

## Observed static contract
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (2 total): 0xbffe3 (FUN_00e9ff75), 0xc02e8 (FUN_00ea02d2)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:16, push:10, pop:9, cmp:3, call:3, jb:2, jmp:2, lea:2, xor:2, test:1, jne:1, mul:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdeeedd, 0xdeee87, 0xe52e9b, 0xdeeee3, 0xe52e9b, 0xdeeecd, 0xdeeeb0, 0xe52e8d

## Supported behavioral claims
This body a 58-instruction body over 157 retained bytes with 2 observed direct callers. Mnemonic profile: mov:16, push:10, pop:9, cmp:3, call:3, jb:2, jmp:2, lea:2. Branch census: {"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0xbffe3 (FUN_00e9ff75), 0xc02e8 (FUN_00ea02d2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xee50; no runtime behavior is claimed.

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
00deee50 push ebp
00deee51 mov ebp esp
00deee53 mov eax dword ptr [0x14a8b0c]
00deee58 push ebx
00deee59 push esi
00deee5a push edi
00deee5b mov edi dword ptr [ebp + 8]
00deee5e cmp edi eax
00deee60 jb 0xdeeedd
00deee62 test eax eax
00deee64 jne 0xdeee87
00deee66 push 0x10
00deee68 pop ebx
00deee69 push 0x80
00deee6e call 0xe52e9b
00deee73 mov esi eax
00deee75 mov dword ptr [ebp + 8] esi
00deee78 pop ecx
00deee79 mov dword ptr [0x14a8b08] esi
00deee7f mov dword ptr [0x14a8b0c] ebx
00deee85 jmp 0xdeeee3
00deee87 lea ebx [eax + eax]
00deee8a xor ecx ecx
00deee8c push 8
00deee8e pop edx
00deee8f mov eax ebx
00deee91 mul edx
00deee93 seto cl
00deee96 neg ecx
00deee98 or ecx eax
00deee9a push ecx
00deee9b call 0xe52e9b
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
