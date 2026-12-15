# FUN_00f1caad (0x13caad)

- Ticket: T-526
- RVA: `0x13caad` / VA: `0xf1caad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 83 bytes, decoded 83 bytes, 36 instructions
- Body SHA256: `929e71f454b01c706bb76f15619c90ab96ac9cc3d882c1e21515cf0b41926825`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-526-0x13caad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x13caad.txt`

<!-- procedure-contracts: 0x13caad -->

## Observed static contract
- Direct callees observed: 0x1345ea (FUN_00f145ea), 0x19142c (FUN_00f7142c)
- Direct callers observed (3 total): 0x13c7b5 (FUN_00f1c688), 0x13c9c0 (FUN_00f1c847), 0x189ee4 (FUN_00f69dbc)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:5, pop:5, cmp:2, jne:2, add:2, test:2, je:2, call:2, lea:1, xor:1, inc:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf1cacf, 0xf1cac0, 0xf1caf9, 0xf1caf9, 0xf145ea, 0xf1caf1, 0xf7142c, 0xf1cae1

## Supported behavioral claims
A 36-instruction body over 83 retained bytes with 3 observed direct callers. Mnemonic profile: mov:6, push:5, pop:5, cmp:2, jne:2, add:2, test:2, je:2, call:2, lea:1, xor:1, inc:1. Branch census: {"calls_direct": 2, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1345ea (FUN_00f145ea), 0x19142c (FUN_00f7142c). Direct callers (sample): 0x13c7b5 (FUN_00f1c688), 0x13c9c0 (FUN_00f1c847), 0x189ee4 (FUN_00f69dbc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x13caad; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00f1caad push ebp
00f1caae mov ebp esp
00f1cab0 push ebx
00f1cab1 push esi
00f1cab2 push edi
00f1cab3 lea esi [ecx + 0x7f4]
00f1cab9 xor edx edx
00f1cabb push 5
00f1cabd mov eax esi
00f1cabf pop edi
00f1cac0 cmp dword ptr [eax] 0
00f1cac3 jne 0xf1cacf
00f1cac5 inc edx
00f1cac6 add eax 4
00f1cac9 cmp edx edi
00f1cacb jl 0xf1cac0
00f1cacd jmp 0xf1caf9
00f1cacf mov ebx dword ptr [ebp + 8]
00f1cad2 mov ecx dword ptr [ebx + 0x4b8]
00f1cad8 test ecx ecx
00f1cada je 0xf1caf9
00f1cadc call 0xf145ea
00f1cae1 mov edx dword ptr [esi]
00f1cae3 test edx edx
00f1cae5 je 0xf1caf1
00f1cae7 mov ecx ebx
00f1cae9 call 0xf7142c
00f1caee and dword ptr [esi] 0
00f1caf1 add esi 4
00f1caf4 sub edi 1
00f1caf7 jne 0xf1cae1
00f1caf9 pop edi
```

## Acceptance
The per-RVA result in [acceptance-t526.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t526.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-526` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
