# FUN_00e3f3ac (0x5f3ac)

- Ticket: T-313
- RVA: `0x5f3ac` / VA: `0xe3f3ac`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 97 bytes, decoded 97 bytes, 37 instructions
- Body SHA256: `d953681ad7595b6c9e65ec5ea63b2005bb1a8bb37ef796ec37f286325d10248f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-313-0x5f3ac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5f3ac.txt`

<!-- procedure-contracts: 0x5f3ac -->

## Observed static contract
- Direct callees observed: 0x623a3 (FUN_00e423a3), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:13, push:9, xor:2, pop:2, call:2, sub:1, cmp:1, jne:1, test:1, je:1, lea:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0x123c034, 0xe3f400, 0xe3f400, 0xe423a3, 0xe52e4c

## Supported behavioral claims
This body a 37-instruction body over 97 retained bytes with 0 observed direct callers. Mnemonic profile: mov:13, push:9, xor:2, pop:2, call:2, sub:1, cmp:1, jne:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x623a3 (FUN_00e423a3), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5f3ac; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
00e3f3ac push ebp
00e3f3ad mov ebp esp
00e3f3af sub esp 0xc
00e3f3b2 mov eax dword ptr [0x123c034]
00e3f3b7 xor eax ebp
00e3f3b9 mov dword ptr [ebp - 4] eax
00e3f3bc mov ecx dword ptr [ebp + 0xc]
00e3f3bf push esi
00e3f3c0 mov esi dword ptr [ebp + 8]
00e3f3c3 cmp dword ptr [ecx + 0x24] 2
00e3f3c7 jne 0xe3f400
00e3f3c9 mov edx dword ptr [esi + 0x804]
00e3f3cf test edx edx
00e3f3d1 je 0xe3f400
00e3f3d3 mov eax dword ptr [ecx + 0x20]
00e3f3d6 push 8
00e3f3d8 push 0
00e3f3da push 0
00e3f3dc mov eax dword ptr [eax + 4]
00e3f3df push dword ptr [esi + 0x808]
00e3f3e5 mov dword ptr [ebp - 0xc] eax
00e3f3e8 mov eax dword ptr [ecx + 8]
00e3f3eb mov ecx esi
00e3f3ed mov dword ptr [ebp - 8] eax
00e3f3f0 lea eax [ebp - 0xc]
00e3f3f3 push eax
00e3f3f4 push edx
00e3f3f5 push 3
00e3f3f7 pop edx
00e3f3f8 call 0xe423a3
00e3f3fd add esp 0x18
00e3f400 mov ecx dword ptr [ebp - 4]
```

## Acceptance
The per-RVA result in [acceptance-t313.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t313.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-313` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
