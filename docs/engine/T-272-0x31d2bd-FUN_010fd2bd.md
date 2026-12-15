# FUN_010fd2bd (0x31d2bd)

- Ticket: T-272
- RVA: `0x31d2bd` / VA: `0x10fd2bd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 136 bytes, decoded 136 bytes, 55 instructions
- Body SHA256: `fcae4021084b85f9e3dafd97c7f789a6d1a60288fab27db15f05aa0562a3398e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-272-0x31d2bd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31d2bd.txt`

<!-- procedure-contracts: 0x31d2bd -->

## Observed static contract
- Direct callees observed: 0x59554 (FUN_00e39554), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x326f60 (FUN_01106e78)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 7, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:19, je:7, jmp:5, test:5, push:4, xor:4, lea:2, cmp:2, call:2, pop:2, sub:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0x123c034, 0x10fd2e6, 0x10fd2e8, 0x10fd333, 0x10fd303, 0x10fd305, 0x10fd333, 0x10fd311

## Supported behavioral claims
This body a 55-instruction body over 136 retained bytes with 1 observed direct callers. Mnemonic profile: mov:19, je:7, jmp:5, test:5, push:4, xor:4, lea:2, cmp:2. Branch census: {"calls_direct": 2, "jumps_conditional": 7, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x59554 (FUN_00e39554), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x326f60 (FUN_01106e78). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x31d2bd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 55 instructions)
```asm
010fd2bd push ebp
010fd2be mov ebp esp
010fd2c0 sub esp 0x10
010fd2c3 mov eax dword ptr [0x123c034]
010fd2c8 xor eax ebp
010fd2ca mov dword ptr [ebp - 4] eax
010fd2cd mov edx ecx
010fd2cf push esi
010fd2d0 xor esi esi
010fd2d2 push edi
010fd2d3 mov edi dword ptr [ebp + 8]
010fd2d6 lea eax [edx + 0x17c]
010fd2dc cmp byte ptr [eax] 0
010fd2df je 0x10fd2e6
010fd2e1 mov ecx dword ptr [eax + 0xc]
010fd2e4 jmp 0x10fd2e8
010fd2e6 mov ecx esi
010fd2e8 test ecx ecx
010fd2ea je 0x10fd333
010fd2ec mov dword ptr [ebp - 0x10] eax
010fd2ef mov eax dword ptr [edx + 0x180]
010fd2f5 mov dword ptr [ebp - 0xc] eax
010fd2f8 mov dword ptr [ebp - 8] esi
010fd2fb test eax eax
010fd2fd je 0x10fd303
010fd2ff mov ecx dword ptr [eax]
010fd301 jmp 0x10fd305
010fd303 mov ecx esi
010fd305 test ecx ecx
010fd307 je 0x10fd333
010fd309 test eax eax
010fd30b je 0x10fd311
```

## Acceptance
The per-RVA result in [acceptance-t272.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t272.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-272` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
