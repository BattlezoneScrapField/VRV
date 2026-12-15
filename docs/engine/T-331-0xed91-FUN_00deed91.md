# FUN_00deed91 (0xed91)

- Ticket: T-331
- RVA: `0xed91` / VA: `0xdeed91`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 157 bytes, decoded 157 bytes, 58 instructions
- Body SHA256: `33916ade419ad88645ac25f143c96e5301249181556274043f5fc5f1abe37a6d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xed91.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xed91.txt`

<!-- procedure-contracts: 0xed91 -->

## Observed static contract
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (2 total): 0xbffcf (FUN_00e9ff75), 0xc02c5 (FUN_00ea02b0)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:16, push:10, pop:9, cmp:3, call:3, jb:2, jmp:2, lea:2, xor:2, test:1, jne:1, mul:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdeee1e, 0xdeedc8, 0xe52e9b, 0xdeee24, 0xe52e9b, 0xdeee0e, 0xdeedf1, 0xe52e8d

## Supported behavioral claims
This body a 58-instruction body over 157 retained bytes with 2 observed direct callers. Mnemonic profile: mov:16, push:10, pop:9, cmp:3, call:3, jb:2, jmp:2, lea:2. Branch census: {"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0xbffcf (FUN_00e9ff75), 0xc02c5 (FUN_00ea02b0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xed91; no runtime behavior is claimed.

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
00deed91 push ebp
00deed92 mov ebp esp
00deed94 mov eax dword ptr [0x14ad360]
00deed99 push ebx
00deed9a push esi
00deed9b push edi
00deed9c mov edi dword ptr [ebp + 8]
00deed9f cmp edi eax
00deeda1 jb 0xdeee1e
00deeda3 test eax eax
00deeda5 jne 0xdeedc8
00deeda7 push 0x10
00deeda9 pop ebx
00deedaa push 0x80
00deedaf call 0xe52e9b
00deedb4 mov esi eax
00deedb6 mov dword ptr [ebp + 8] esi
00deedb9 pop ecx
00deedba mov dword ptr [0x14ad35c] esi
00deedc0 mov dword ptr [0x14ad360] ebx
00deedc6 jmp 0xdeee24
00deedc8 lea ebx [eax + eax]
00deedcb xor ecx ecx
00deedcd push 8
00deedcf pop edx
00deedd0 mov eax ebx
00deedd2 mul edx
00deedd4 seto cl
00deedd7 neg ecx
00deedd9 or ecx eax
00deeddb push ecx
00deeddc call 0xe52e9b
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
