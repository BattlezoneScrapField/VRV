# FUN_00ea50ab (0xc50ab)

- Ticket: T-306
- RVA: `0xc50ab` / VA: `0xea50ab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 124 bytes, decoded 124 bytes, 51 instructions
- Body SHA256: `3f6b373da4abe13e20f166539a5fc672f7b50cd70a5809cdbab98671b97cdeb3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-306-0xc50ab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc50ab.txt`

<!-- procedure-contracts: 0xc50ab -->

## Observed static contract
- Direct callees observed: 0x22211b (FUN_0100211b), 0xabb1 (FUN_00deabb1), 0x22211b (FUN_0100211b)
- Direct callers observed (1 total): 0xc5071 (FUN_00ea4d59)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:16, test:5, push:4, xor:4, pop:4, jne:3, call:3, je:2, div:2, jle:2, sub:2, jmp:2
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xea5109, 0xea5123, 0x100211b, 0xea50e9, 0xea50e1, 0xea5123, 0xdeabb1, 0x100211b

## Supported behavioral claims
This body a 51-instruction body over 124 retained bytes with 1 observed direct callers. Mnemonic profile: mov:16, test:5, push:4, xor:4, pop:4, jne:3, call:3, je:2. Branch census: {"calls_direct": 3, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x22211b (FUN_0100211b), 0xabb1 (FUN_00deabb1), 0x22211b (FUN_0100211b). Direct callers (sample): 0xc5071 (FUN_00ea4d59). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc50ab; no runtime behavior is claimed.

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
00ea50ab push ebp
00ea50ac mov ebp esp
00ea50ae mov ecx dword ptr [0x126d92c]
00ea50b4 push ebx
00ea50b5 mov ebx dword ptr [ebp + 0xc]
00ea50b8 push esi
00ea50b9 mov esi dword ptr [ecx + 0x10]
00ea50bc push edi
00ea50bd mov edi dword ptr [ebp + 8]
00ea50c0 test esi esi
00ea50c2 jne 0xea5109
00ea50c4 mov ecx dword ptr [0x126d8c4]
00ea50ca mov esi dword ptr [ecx + 0x10]
00ea50cd test esi esi
00ea50cf je 0xea5123
00ea50d1 call 0x100211b
00ea50d6 xor edx edx
00ea50d8 div esi
00ea50da mov eax dword ptr [ecx + 4]
00ea50dd test edx edx
00ea50df jle 0xea50e9
00ea50e1 mov eax dword ptr [eax + 4]
00ea50e4 sub edx 1
00ea50e7 jne 0xea50e1
00ea50e9 mov ecx dword ptr [eax + 0xc]
00ea50ec test ecx ecx
00ea50ee je 0xea5123
00ea50f0 call 0xdeabb1
00ea50f5 mov ecx dword ptr [eax + 0x30]
00ea50f8 mov dword ptr [edi] ecx
00ea50fa mov eax dword ptr [eax + 0x38]
00ea50fd mov dword ptr [ebx] eax
```

## Acceptance
The per-RVA result in [acceptance-t306.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t306.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-306` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
