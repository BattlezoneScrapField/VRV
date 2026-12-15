# FUN_00e6ddb0 (0x8ddb0)

- Ticket: T-337
- RVA: `0x8ddb0` / VA: `0xe6ddb0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 83 bytes, decoded 83 bytes, 39 instructions
- Body SHA256: `62cdcda56c1130306c0ee0e17a684b1a117a567082eaae1b8818a79b45edf8ec`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x8ddb0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x8ddb0.txt`

<!-- procedure-contracts: 0x8ddb0 -->

## Observed static contract
- Direct callees observed: 0x8dee0 (FUN_00e6dee0), 0x8dee0 (FUN_00e6dee0)
- Direct callers observed (3 total): 0x748b2 (FUN_00e54860), 0x74a26 (FUN_00e549c0), 0x8cda9 (FUN_00e6ccf0)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "returns": 3}`
- Mnemonic profile: push:9, pop:9, mov:7, ret:3, cmp:2, jbe:2, call:2, add:2, xor:1, test:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0xe6ddda, 0xe6dee0, 0xe6ddfd, 0xe6ddf7, 0xe6dee0

## Supported behavioral claims
This body a 39-instruction body over 83 retained bytes with 3 observed direct callers. Mnemonic profile: push:9, pop:9, mov:7, ret:3, cmp:2, jbe:2, call:2, add:2. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "returns": 3}. Resolved callees (sample): 0x8dee0 (FUN_00e6dee0), 0x8dee0 (FUN_00e6dee0). Direct callers (sample): 0x748b2 (FUN_00e54860), 0x74a26 (FUN_00e549c0), 0x8cda9 (FUN_00e6ccf0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x8ddb0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00e6ddb0 push ebp
00e6ddb1 mov ebp esp
00e6ddb3 push esi
00e6ddb4 mov esi dword ptr [ebp + 0x14]
00e6ddb7 push edi
00e6ddb8 mov edi dword ptr [esi]
00e6ddba cmp edi 1
00e6ddbd jbe 0xe6ddda
00e6ddbf push dword ptr [ebp + 0x10]
00e6ddc2 push dword ptr [ebp + 0xc]
00e6ddc5 push dword ptr [ebp + 8]
00e6ddc8 call 0xe6dee0
00e6ddcd add esp 0xc
00e6ddd0 cmp edi eax
00e6ddd2 jbe 0xe6ddfd
00e6ddd4 pop edi
00e6ddd5 xor al al
00e6ddd7 pop esi
00e6ddd8 pop ebp
00e6ddd9 ret
00e6ddda test edi edi
00e6dddc jne 0xe6ddf7
00e6ddde push dword ptr [ebp + 0x10]
00e6dde1 push dword ptr [ebp + 0xc]
00e6dde4 push dword ptr [ebp + 8]
00e6dde7 call 0xe6dee0
00e6ddec add esp 0xc
00e6ddef mov dword ptr [esi] eax
00e6ddf1 mov al 1
00e6ddf3 pop edi
00e6ddf4 pop esi
00e6ddf5 pop ebp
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
