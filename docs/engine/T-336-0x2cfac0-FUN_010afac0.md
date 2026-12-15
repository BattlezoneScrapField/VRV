# FUN_010afac0 (0x2cfac0)

- Ticket: T-336
- RVA: `0x2cfac0` / VA: `0x10afac0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 495 bytes, decoded 495 bytes, 173 instructions
- Body SHA256: `eb4e89798d2471d8b63ad3377212cd45cfb4ed51bd2ccedf90a049a22172b33f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2cfac0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2cfac0.txt`

<!-- procedure-contracts: 0x2cfac0 -->

## Observed static contract
- Direct callees observed: 0x2de9c0 (FUN_010be9c0), 0x2de3f0 (FUN_010be3f0)
- Direct callers observed (3 total): 0x2d057e (FUN_010b0230), 0x2d3a4a (FUN_010b3890), 0x2d3b28 (FUN_010b3890)
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 18, "jumps_direct": 2, "returns": 2}`
- Mnemonic profile: mov:78, push:11, cmp:11, pop:8, test:7, je:7, xor:6, lea:6, jne:6, sub:4, call:4, add:2
- SSE/FPU mnemonics: comiss, movss
- Stack memory operands: 31
- Image immediates referenced: 0x11334f4, 0x10afae4, 0x10be9c0, 0x10afb29, 0x10afb12, 0x10afb45, 0x10afca3, 0x10afca3

## Supported behavioral claims
This body a 173-instruction body over 495 retained bytes with 3 observed direct callers. Mnemonic profile: mov:78, push:11, cmp:11, pop:8, test:7, je:7, xor:6, lea:6. Branch census: {"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 18, "jumps_direct": 2, "returns": 2}. Resolved callees (sample): 0x2de9c0 (FUN_010be9c0), 0x2de3f0 (FUN_010be3f0). Direct callers (sample): 0x2d057e (FUN_010b0230), 0x2d3a4a (FUN_010b3890), 0x2d3b28 (FUN_010b3890). SSE/FPU mnemonics: comiss, movss. These are static observations from the retained linear decode of 0x2cfac0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 173 instructions)
```asm
010afac0 push ebp
010afac1 mov ebp esp
010afac3 sub esp 0x48
010afac6 push ebx
010afac7 push esi
010afac8 push edi
010afac9 mov esi ecx
010afacb push 0x1000
010afad0 mov dword ptr [ebp - 0x10] esi
010afad3 call dword ptr [0x11334f4]
010afad9 test eax eax
010afadb je 0x10afae4
010afadd mov dword ptr [esi + 0x40] 1
010afae4 xor ecx ecx
010afae6 xor edx edx
010afae8 push ecx
010afae9 push 1
010afaeb push ecx
010afaec mov dword ptr [ebp - 0x14] edx
010afaef mov dword ptr [ebp - 0x1c] ecx
010afaf2 call 0x10be9c0
010afaf7 xor edi edi
010afaf9 mov dword ptr [ebp - 0x18] eax
010afafc mov ebx dword ptr [eax + 0x18]
010afaff mov ecx ebx
010afb01 mov edx dword ptr [eax + 0x1c]
010afb04 cmp ecx edx
010afb06 je 0x10afb29
010afb08 lea eax [esi + 4]
010afb0b mov dword ptr [ebp - 0xc] eax
010afb0e mov eax dword ptr [eax]
010afb10 mov esi eax
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
