# FUN_010dbae0 (0x2fbae0)

- Ticket: T-332
- RVA: `0x2fbae0` / VA: `0x10dbae0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 487 bytes, decoded 487 bytes, 166 instructions
- Body SHA256: `638b5dacba82fe3a65c0c17bb2996be06b4cbedda7ad15b5956157951291a9d6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x2fbae0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2fbae0.txt`

<!-- procedure-contracts: 0x2fbae0 -->

## Observed static contract
- Direct callees observed: 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f)
- Direct callers observed (1 total): 0x2fbaa4 (FUN_010db460)
- Branch census: `{"calls_direct": 17, "jumps_conditional": 7, "returns": 1}`
- Mnemonic profile: mov:55, push:36, call:17, lea:11, xor:9, add:8, cmp:6, movzx:6, pop:4, inc:3, jb:3, jbe:2
- SSE/FPU mnemonics: none
- Stack memory operands: 31
- Image immediates referenced: 0x123c034, 0x10dbcb6, 0x10dbb2d, 0x10dbb15, 0xe7ca7f, 0xe7ca7f, 0xe7ca7f, 0xe7ca7f

## Supported behavioral claims
This body a 166-instruction body over 487 retained bytes with 1 observed direct callers. Mnemonic profile: mov:55, push:36, call:17, lea:11, xor:9, add:8, cmp:6, movzx:6. Branch census: {"calls_direct": 17, "jumps_conditional": 7, "returns": 1}. Resolved callees (sample): 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f), 0x9ca7f (FUN_00e7ca7f). Direct callers (sample): 0x2fbaa4 (FUN_010db460). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2fbae0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 166 instructions)
```asm
010dbae0 push ebp
010dbae1 mov ebp esp
010dbae3 sub esp 0x20
010dbae6 mov eax dword ptr [0x123c034]
010dbaeb xor eax ebp
010dbaed mov dword ptr [ebp - 4] eax
010dbaf0 push ebx
010dbaf1 push esi
010dbaf2 push edi
010dbaf3 mov edi edx
010dbaf5 mov esi ecx
010dbaf7 mov dword ptr [ebp - 0x18] edi
010dbafa mov ebx dword ptr [edi + 0x3ac]
010dbb00 test ebx ebx
010dbb02 je 0x10dbcb6
010dbb08 xor ecx ecx
010dbb0a xor edx edx
010dbb0c mov dword ptr [ebp - 8] ecx
010dbb0f cmp dword ptr [ebx] ecx
010dbb11 jbe 0x10dbb2d
010dbb13 xor edi edi
010dbb15 mov eax dword ptr [ebx + 0x10]
010dbb18 lea edi [edi + 0x14]
010dbb1b inc edx
010dbb1c movzx eax word ptr [edi + eax - 6]
010dbb21 add ecx eax
010dbb23 mov dword ptr [ebp - 8] ecx
010dbb26 cmp edx dword ptr [ebx]
010dbb28 jb 0x10dbb15
010dbb2a mov edi dword ptr [ebp - 0x18]
010dbb2d mov ecx dword ptr [esi + 0xc]
010dbb30 lea eax [ebp - 0x10]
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
