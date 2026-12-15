# FUN_00e0b1cc (0x2b1cc)

- Ticket: T-332
- RVA: `0x2b1cc` / VA: `0xe0b1cc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 68 bytes, decoded 68 bytes, 34 instructions
- Body SHA256: `1d0be6ee137dde2192654f546c5d1f8b824b191b5d05ec831f70fc4f04c44d52`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x2b1cc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2b1cc.txt`

<!-- procedure-contracts: 0x2b1cc -->

## Observed static contract
- Direct callees observed: 0x120ed (FUN_00df20ed), 0xb26e (FUN_00deb26e), 0xb26e (FUN_00deb26e)
- Direct callers observed (1 total): 0x1e35e8 (FUN_00fc357f)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:7, pop:7, call:3, cmp:2, and:1, je:1, lea:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe0b203, 0xdf20ed, 0xdeb26e, 0xe0b1e6, 0xdeb26e

## Supported behavioral claims
This body a 34-instruction body over 68 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:7, pop:7, call:3, cmp:2, and:1, je:1, lea:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x120ed (FUN_00df20ed), 0xb26e (FUN_00deb26e), 0xb26e (FUN_00deb26e). Direct callers (sample): 0x1e35e8 (FUN_00fc357f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2b1cc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 34 instructions)
```asm
00e0b1cc push ebx
00e0b1cd push edi
00e0b1ce mov edi ecx
00e0b1d0 mov eax dword ptr [edi]
00e0b1d2 mov ebx dword ptr [eax]
00e0b1d4 mov dword ptr [eax] eax
00e0b1d6 mov eax dword ptr [edi]
00e0b1d8 mov dword ptr [eax + 4] eax
00e0b1db and dword ptr [edi + 4] 0
00e0b1df mov eax dword ptr [edi]
00e0b1e1 cmp ebx eax
00e0b1e3 je 0xe0b203
00e0b1e5 push esi
00e0b1e6 mov esi dword ptr [ebx]
00e0b1e8 lea ecx [ebx + 0x10]
00e0b1eb call 0xdf20ed
00e0b1f0 push 0x28
00e0b1f2 push ebx
00e0b1f3 call 0xdeb26e
00e0b1f8 mov eax dword ptr [edi]
00e0b1fa mov ebx esi
00e0b1fc pop ecx
00e0b1fd pop ecx
00e0b1fe cmp esi eax
00e0b200 jne 0xe0b1e6
00e0b202 pop esi
00e0b203 push 0x28
00e0b205 push eax
00e0b206 call 0xdeb26e
00e0b20b pop ecx
00e0b20c pop ecx
00e0b20d pop edi
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
