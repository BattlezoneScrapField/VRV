# FUN_00df8bba (0x18bba)

- Ticket: T-331
- RVA: `0x18bba` / VA: `0xdf8bba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 190 bytes, decoded 190 bytes, 69 instructions
- Body SHA256: `1ab40b9d605db4f6fc45c4f1feb75e6911c43a2a1fbce274d393ae7f1d68077a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x18bba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18bba.txt`

<!-- procedure-contracts: 0x18bba -->

## Observed static contract
- Direct callees observed: 0xb073 (FUN_00deb073), 0xb0ff (FUN_00deb0ff), 0xb26e (FUN_00deb26e), 0xb067 (FUN_00deb067)
- Direct callers observed (1 total): 0x18caf (FUN_00df8c79)
- Branch census: `{"calls_direct": 4, "calls_indirect": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:27, push:14, lea:6, call:6, pop:3, sub:2, cmp:2, jb:2, xor:2, add:2, jmp:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 11
- Image immediates referenced: 0xdf8c73, 0xdeb073, 0xdeb0ff, 0xdf8c4a, 0x11335f8, 0xdeb26e, 0xdf8c68, 0x11335f8

## Supported behavioral claims
This body a 69-instruction body over 190 retained bytes with 1 observed direct callers. Mnemonic profile: mov:27, push:14, lea:6, call:6, pop:3, sub:2, cmp:2, jb:2. Branch census: {"calls_direct": 4, "calls_indirect": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb073 (FUN_00deb073), 0xb0ff (FUN_00deb0ff), 0xb26e (FUN_00deb26e), 0xb067 (FUN_00deb067). Direct callers (sample): 0x18caf (FUN_00df8c79). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x18bba; no runtime behavior is claimed.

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
00df8bba push ebp
00df8bbb mov ebp esp
00df8bbd sub esp 0xc
00df8bc0 push ebx
00df8bc1 mov ebx ecx
00df8bc3 mov eax 0x7ffffffe
00df8bc8 push esi
00df8bc9 push edi
00df8bca mov ecx dword ptr [ebx + 0x10]
00df8bcd sub eax ecx
00df8bcf mov dword ptr [ebp - 4] ecx
00df8bd2 cmp eax 1
00df8bd5 jb 0xdf8c73
00df8bdb mov eax dword ptr [ebx + 0x14]
00df8bde lea edi [ecx + 1]
00df8be1 push edi
00df8be2 mov ecx ebx
00df8be4 mov dword ptr [ebp - 8] eax
00df8be7 call 0xdeb073
00df8bec mov esi eax
00df8bee mov ecx ebx
00df8bf0 lea eax [esi + 1]
00df8bf3 push eax
00df8bf4 call 0xdeb0ff
00df8bf9 cmp dword ptr [ebp - 8] 8
00df8bfd mov edx dword ptr [ebp - 4]
00df8c00 mov dword ptr [ebx + 0x14] esi
00df8c03 mov dword ptr [ebp - 0xc] eax
00df8c06 mov dword ptr [ebx + 0x10] edi
00df8c09 lea esi [edx + edx]
00df8c0c jb 0xdf8c4a
00df8c0e mov esi dword ptr [ebx]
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
