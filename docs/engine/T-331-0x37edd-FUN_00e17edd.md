# FUN_00e17edd (0x37edd)

- Ticket: T-331
- RVA: `0x37edd` / VA: `0xe17edd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 136 bytes, decoded 136 bytes, 61 instructions
- Body SHA256: `7e1ae57ca26f41eb288a3548c171b7422865d14622814dd302f881360994010e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x37edd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x37edd.txt`

<!-- procedure-contracts: 0x37edd -->

## Observed static contract
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x72ea4 (free)
- Direct callers observed (6 total): 0x5bd0 (unnamed), 0x5c00 (unnamed), 0x5c30 (unnamed), 0x5c60 (unnamed), 0x37e40 (FUN_00e17e07), 0x37ebc (FUN_00e17e9d)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:18, push:7, pop:7, cmp:4, test:3, je:3, jbe:2, xor:2, call:2, add:1, and:1, mul:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xe17f5f, 0xe52e9b, 0xe17f31, 0xe17f33, 0xe17f1f, 0xe17f33, 0xe17f5b, 0xe17f54

## Supported behavioral claims
This body a 61-instruction body over 136 retained bytes with 6 observed direct callers. Mnemonic profile: mov:18, push:7, pop:7, cmp:4, test:3, je:3, jbe:2, xor:2. Branch census: {"calls_direct": 2, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x72e9b (FUN_00e52e9b), 0x72ea4 (free). Direct callers (sample): 0x5bd0 (unnamed), 0x5c00 (unnamed), 0x5c30 (unnamed), 0x5c60 (unnamed), 0x37e40 (FUN_00e17e07), 0x37ebc (FUN_00e17e9d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x37edd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 61 instructions)
```asm
00e17edd push ebp
00e17ede mov ebp esp
00e17ee0 push esi
00e17ee1 push edi
00e17ee2 mov edi ecx
00e17ee4 mov esi dword ptr [edi + 0xc]
00e17ee7 add esi dword ptr [ebp + 8]
00e17eea and esi dword ptr [edi + 0x10]
00e17eed cmp esi dword ptr [edi + 4]
00e17ef0 jbe 0xe17f5f
00e17ef2 push ebx
00e17ef3 mov ebx dword ptr [edi + 8]
00e17ef6 xor ecx ecx
00e17ef8 push 8
00e17efa pop edx
00e17efb mov eax esi
00e17efd mul edx
00e17eff seto cl
00e17f02 neg ecx
00e17f04 or ecx eax
00e17f06 push ecx
00e17f07 call 0xe52e9b
00e17f0c xor edx edx
00e17f0e mov dword ptr [ebp + 8] eax
00e17f11 pop ecx
00e17f12 test eax eax
00e17f14 je 0xe17f31
00e17f16 mov dword ptr [ebp + 8] esi
00e17f19 mov ecx eax
00e17f1b test esi esi
00e17f1d je 0xe17f33
00e17f1f dec dword ptr [ebp + 8]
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
