# FUN_00e1b7fe (0x3b7fe)

- Ticket: T-299
- RVA: `0x3b7fe` / VA: `0xe1b7fe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 168 bytes, decoded 168 bytes, 69 instructions
- Body SHA256: `61417fc02fa5dd43dcfc3432dd068f1bd82e999d060a366e20490aedfe874948`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-299-0x3b7fe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3b7fe.txt`

<!-- procedure-contracts: 0x3b7fe -->

## Observed static contract
- Direct callees observed: 0x1650f (FUN_00df650f), 0x3b8cc (FUN_00e1b8cc), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x22d92b (FUN_0100d8f2)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:21, cmp:11, push:9, jne:4, je:4, xor:3, lea:3, call:3, pop:3, jae:2, jmp:2, cmovb:1
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0x123c034, 0xe1b848, 0xe1b832, 0xe1b842, 0xe1b83e, 0xe1b828, 0xe1b853, 0xe1b871

## Supported behavioral claims
This body a 69-instruction body over 168 retained bytes with 1 observed direct callers. Mnemonic profile: mov:21, cmp:11, push:9, jne:4, je:4, xor:3, lea:3, call:3. Branch census: {"calls_direct": 3, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1650f (FUN_00df650f), 0x3b8cc (FUN_00e1b8cc), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x22d92b (FUN_0100d8f2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3b7fe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 69 instructions)
```asm
00e1b7fe push ebp
00e1b7ff mov ebp esp
00e1b801 push ecx
00e1b802 push ecx
00e1b803 mov eax dword ptr [0x123c034]
00e1b808 xor eax ebp
00e1b80a mov dword ptr [ebp - 4] eax
00e1b80d mov ecx dword ptr [0x1855e24]
00e1b813 push ebx
00e1b814 push esi
00e1b815 push edi
00e1b816 mov eax dword ptr [ecx + 4]
00e1b819 mov ebx ecx
00e1b81b mov edi dword ptr [ebp + 8]
00e1b81e mov esi ecx
00e1b820 cmp byte ptr [eax + 0xd] 0
00e1b824 jne 0xe1b848
00e1b826 mov edx dword ptr [edi]
00e1b828 cmp dword ptr [eax + 0x10] edx
00e1b82b jae 0xe1b832
00e1b82d mov eax dword ptr [eax + 8]
00e1b830 jmp 0xe1b842
00e1b832 cmp byte ptr [esi + 0xd] 0
00e1b836 je 0xe1b83e
00e1b838 cmp edx dword ptr [eax + 0x10]
00e1b83b cmovb esi eax
00e1b83e mov ebx eax
00e1b840 mov eax dword ptr [eax]
00e1b842 cmp byte ptr [eax + 0xd] 0
00e1b846 je 0xe1b828
00e1b848 cmp byte ptr [esi + 0xd] 0
00e1b84c lea eax [ecx + 4]
```

## Acceptance
The per-RVA result in [acceptance-t299.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t299.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-299` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
