# FUN_00e9bc4a (0xbbc4a)

- Ticket: T-315
- RVA: `0xbbc4a` / VA: `0xe9bc4a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 686 bytes, decoded 686 bytes, 169 instructions
- Body SHA256: `12936a948858e8693fbe7ddfb4b3f460a8542eb71d43a59ea7c6a64bccacefb2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-315-0xbbc4a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbbc4a.txt`

<!-- procedure-contracts: 0xbbc4a -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xc384c (FUN_00ea384c), 0x18af41 (FUN_00f6af41), 0x15cb50 (FUN_00f3cb50), 0x131298 (FUN_00f11298), 0x173c65 (FUN_00f53c65), 0x15cb50 (FUN_00f3cb50), 0x131298 (FUN_00f11298)
- Direct callers observed (1 total): 0xbb9c3 (unnamed)
- Branch census: `{"calls_direct": 10, "calls_indirect": 2, "jumps_conditional": 24, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:74, call:12, cmp:12, test:11, and:8, jle:7, jne:6, push:5, movss:4, je:4, jg:4, jmp:4
- SSE/FPU mnemonics: addss, maxss, movss, mulss
- Stack memory operands: 36
- Image immediates referenced: 0x111d77c, 0xe539f5, 0x11fd5e4, 0xea384c, 0x1188cc0, 0xe9beee, 0xe9beee, 0xe9bd6c

## Supported behavioral claims
This body a 169-instruction body over 686 retained bytes with 1 observed direct callers. Mnemonic profile: mov:74, call:12, cmp:12, test:11, and:8, jle:7, jne:6, push:5. Branch census: {"calls_direct": 10, "calls_indirect": 2, "jumps_conditional": 24, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xc384c (FUN_00ea384c), 0x18af41 (FUN_00f6af41), 0x15cb50 (FUN_00f3cb50), 0x131298 (FUN_00f11298), 0x173c65 (FUN_00f53c65). Direct callers (sample): 0xbb9c3 (unnamed). SSE/FPU mnemonics: addss, maxss, movss, mulss. These are static observations from the retained linear decode of 0xbbc4a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 169 instructions)
```asm
00e9bc4a push 0x18
00e9bc4c mov eax 0x111d77c
00e9bc51 call 0xe539f5
00e9bc56 mov esi ecx
00e9bc58 mov dword ptr [ebp - 0x24] esi
00e9bc5b mov edi dword ptr [ebp + 0xc]
00e9bc5e mov ebx dword ptr [ebp + 8]
00e9bc61 movss xmm3 dword ptr [0x11fd5e4]
00e9bc69 push edi
00e9bc6a push ebx
00e9bc6b call 0xea384c
00e9bc70 xor eax eax
00e9bc72 mov dword ptr [ebp - 4] eax
00e9bc75 and dword ptr [esi + 0x188] eax
00e9bc7b mov dword ptr [esi] 0x1188cc0
00e9bc81 mov dword ptr [esi + 0x180] eax
00e9bc87 mov dword ptr [esi + 0x184] eax
00e9bc8d mov byte ptr [esi + 0x162] 1
00e9bc94 test edi edi
00e9bc96 je 0xe9beee
00e9bc9c test dword ptr [edi + 0x46c] 0x20000
00e9bca6 je 0xe9beee
00e9bcac mov eax dword ptr [edi]
00e9bcae mov ecx edi
00e9bcb0 call dword ptr [eax + 0xfc]
00e9bcb6 test al al
00e9bcb8 je 0xe9bd6c
00e9bcbe xor eax eax
00e9bcc0 mov dword ptr [ebp - 0x18] eax
00e9bcc3 cmp dword ptr [edi + 0x990] eax
00e9bcc9 jle 0xe9be2a
00e9bccf mov dword ptr [ebp - 0x10] 0x395c
```

## Acceptance
The per-RVA result in [acceptance-t315.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t315.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-315` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
