# FUN_00ebc5cb (0xdc5cb)

- Ticket: T-331
- RVA: `0xdc5cb` / VA: `0xebc5cb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 647 bytes, decoded 647 bytes, 163 instructions
- Body SHA256: `a5ae742fcbc8aa42b75c8f589e5777334a40db2e829df822f117f2f9f9afc35a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xdc5cb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdc5cb.txt`

<!-- procedure-contracts: 0xdc5cb -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xa1bb7 (FUN_00e81bb7), 0xca48 (FUN_00deca48), 0xe6069 (FUN_00ec6069), 0xe678e (FUN_00ec678e), 0xa5dbd (FUN_00e85dbd), 0xe50eb (FUN_00ec50eb), 0xaa780 (FUN_00e8a780)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 16, "calls_indirect": 1, "jumps_conditional": 21, "jumps_direct": 7, "returns": 1}`
- Mnemonic profile: mov:38, call:17, push:15, je:13, movss:12, test:9, jmp:7, pop:6, subss:6, mulss:6, cmp:4, jne:4
- SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss, subss
- Stack memory operands: 5
- Image immediates referenced: 0xebc84f, 0xdeb37d, 0xe81bb7, 0xebc843, 0xdeca48, 0xebc843, 0xebc843, 0xebc7a9

## Supported behavioral claims
This body a 163-instruction body over 647 retained bytes with 0 observed direct callers. Mnemonic profile: mov:38, call:17, push:15, je:13, movss:12, test:9, jmp:7, pop:6. Branch census: {"calls_direct": 16, "calls_indirect": 1, "jumps_conditional": 21, "jumps_direct": 7, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xa1bb7 (FUN_00e81bb7), 0xca48 (FUN_00deca48), 0xe6069 (FUN_00ec6069), 0xe678e (FUN_00ec678e), 0xa5dbd (FUN_00e85dbd). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0xdc5cb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 163 instructions)
```asm
00ebc5cb push ebp
00ebc5cc mov ebp esp
00ebc5ce push ecx
00ebc5cf push ecx
00ebc5d0 push edi
00ebc5d1 mov edi ecx
00ebc5d3 cmp dword ptr [edi + 0x11c] 0x13
00ebc5da je 0xebc84f
00ebc5e0 push ebx
00ebc5e1 push esi
00ebc5e2 lea esi [edi + 0x124]
00ebc5e8 mov ecx dword ptr [esi]
00ebc5ea lea ebx [edi + 0xb4]
00ebc5f0 call 0xdeb37d
00ebc5f5 mov ecx dword ptr [edi + 0x14]
00ebc5f8 mov edx ebx
00ebc5fa push esi
00ebc5fb mov dword ptr [ebx] eax
00ebc5fd call 0xe81bb7
00ebc602 pop ecx
00ebc603 mov ecx dword ptr [ebx]
00ebc605 test ecx ecx
00ebc607 je 0xebc843
00ebc60d mov esi dword ptr [edi + 0x14]
00ebc610 push esi
00ebc611 call 0xdeca48
00ebc616 test al al
00ebc618 jne 0xebc843
00ebc61e xor ebx ebx
00ebc620 cmp dword ptr [esi + 0x4b8] ebx
00ebc626 je 0xebc843
00ebc62c mov eax dword ptr [edi + 0x11c]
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
