# FUN_00ffa8aa (0x21a8aa)

- Ticket: T-321
- RVA: `0x21a8aa` / VA: `0xffa8aa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 367 bytes, decoded 367 bytes, 97 instructions
- Body SHA256: `ac8e5dfe2acef8f1a03945b4f7f2a42f39672460304f984c6ec3ad3026eeda67`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-321-0x21a8aa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21a8aa.txt`

<!-- procedure-contracts: 0x21a8aa -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0x1ee08e (FUN_00fcdf7f), 0x1f0302 (FUN_00fd013f)
- Branch census: `{"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 5, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:36, push:24, xor:5, call:5, cmp:4, je:4, add:3, jmp:3, pop:3, inc:2, lea:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x123c034, 0xffa9be, 0xffa9be, 0x1185e00, 0xffa92c, 0xffa92c, 0xffa91a, 0xffa925

## Supported behavioral claims
This body a 97-instruction body over 367 retained bytes with 2 observed direct callers. Mnemonic profile: mov:36, push:24, xor:5, call:5, cmp:4, je:4, add:3, jmp:3. Branch census: {"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 5, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1ee08e (FUN_00fcdf7f), 0x1f0302 (FUN_00fd013f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21a8aa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 97 instructions)
```asm
00ffa8aa push ebp
00ffa8ab mov ebp esp
00ffa8ad push ecx
00ffa8ae push ecx
00ffa8af mov eax dword ptr [0x123c034]
00ffa8b4 xor eax ebp
00ffa8b6 mov dword ptr [ebp - 4] eax
00ffa8b9 push ebx
00ffa8ba push esi
00ffa8bb mov esi ecx
00ffa8bd push edi
00ffa8be mov edi 0xdeadf00d
00ffa8c3 cmp dword ptr [esi + 0x34] edi
00ffa8c6 je 0xffa9be
00ffa8cc cmp dword ptr [esi + 0x34] 0xc0def00d
00ffa8d3 je 0xffa9be
00ffa8d9 mov eax dword ptr [esi]
00ffa8db lea ecx [ebp - 8]
00ffa8de push 0x1185e00
00ffa8e3 push 4
00ffa8e5 push ecx
00ffa8e6 mov ecx esi
00ffa8e8 call dword ptr [eax + 0x8c]
00ffa8ee cmp dword ptr [ebp - 8] 0xdeadbeef
00ffa8f5 jne 0xffa92c
00ffa8f7 test al al
00ffa8f9 je 0xffa92c
00ffa8fb mov ecx dword ptr [esi + 0x48]
00ffa8fe cmp ecx dword ptr [esi + 0x4c]
00ffa901 je 0xffa91a
00ffa903 mov eax dword ptr [ecx]
00ffa905 mov dword ptr [esi + 0x34] eax
```

## Acceptance
The per-RVA result in [acceptance-t321.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t321.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-321` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
