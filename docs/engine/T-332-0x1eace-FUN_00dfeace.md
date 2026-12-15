# FUN_00dfeace (0x1eace)

- Ticket: T-332
- RVA: `0x1eace` / VA: `0xdfeace`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 38 bytes, decoded 38 bytes, 19 instructions
- Body SHA256: `c17c5cac5506dfe9ea817922e3bfdd8b3a4bb95b1ce7db3818ee4deb431ac297`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x1eace.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eace.txt`

<!-- procedure-contracts: 0x1eace -->

## Observed static contract
- Direct callees observed: 0x1201c (basic_string<char,std::char_traits<char>,std::allocator<char>_>)
- Direct callers observed (5 total): 0x1e82f (FUN_00dfe7bd), 0x1e848 (FUN_00dfe7bd), 0x22c3a (FUN_00e02bbe), 0x22c47 (FUN_00e02bbe), 0x22c54 (FUN_00e02bbe)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, pop:3, add:2, jmp:1, call:1, cmp:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdfeae9, 0xdf201c, 0xdfeadb

## Supported behavioral claims
This body a 19-instruction body over 38 retained bytes with 5 observed direct callers. Mnemonic profile: mov:5, push:4, pop:3, add:2, jmp:1, call:1, cmp:1, jne:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1201c (basic_string<char,std::char_traits<char>,std::allocator<char>_>). Direct callers (sample): 0x1e82f (FUN_00dfe7bd), 0x1e848 (FUN_00dfe7bd), 0x22c3a (FUN_00e02bbe), 0x22c47 (FUN_00e02bbe), 0x22c54 (FUN_00e02bbe). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eace; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00dfeace push ebp
00dfeacf mov ebp esp
00dfead1 push esi
00dfead2 mov esi dword ptr [ebp + 8]
00dfead5 push edi
00dfead6 mov edi dword ptr [ebp + 0x10]
00dfead9 jmp 0xdfeae9
00dfeadb push esi
00dfeadc mov ecx edi
00dfeade call 0xdf201c
00dfeae3 add edi 0x18
00dfeae6 add esi 0x18
00dfeae9 cmp esi dword ptr [ebp + 0xc]
00dfeaec jne 0xdfeadb
00dfeaee mov eax edi
00dfeaf0 pop edi
00dfeaf1 pop esi
00dfeaf2 pop ebp
00dfeaf3 ret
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
