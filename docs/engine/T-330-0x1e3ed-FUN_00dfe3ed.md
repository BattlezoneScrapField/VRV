# FUN_00dfe3ed (0x1e3ed)

- Ticket: T-330
- RVA: `0x1e3ed` / VA: `0xdfe3ed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 115 bytes, decoded 115 bytes, 47 instructions
- Body SHA256: `d44a120e36058fb78d36c2430d4accd67265d3b8309879be7b1095ee4884f424`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1e3ed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e3ed.txt`

<!-- procedure-contracts: 0x1e3ed -->

## Observed static contract
- Direct callees observed: 0xb9f9 (_Fnv1a_append_bytes), 0x1e9d7 (FUN_00dfe9d7)
- Direct callers observed (3 total): 0x1ed14 (unnamed), 0x1690bc (FUN_00f4902d), 0x16aa89 (FUN_00f4a9f8)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:18, push:10, cmp:3, jne:3, pop:3, lea:2, call:2, jmp:2, and:1, add:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xdeb9f9, 0xdfe440, 0xdfe437, 0xdfe44a, 0xdfe44a, 0xdfe44a, 0xdfe9d7

## Supported behavioral claims
This body a 47-instruction body over 115 retained bytes with 3 observed direct callers. Mnemonic profile: mov:18, push:10, cmp:3, jne:3, pop:3, lea:2, call:2, jmp:2. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xb9f9 (_Fnv1a_append_bytes), 0x1e9d7 (FUN_00dfe9d7). Direct callers (sample): 0x1ed14 (unnamed), 0x1690bc (FUN_00f4902d), 0x16aa89 (FUN_00f4a9f8). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e3ed; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 47 instructions)
```asm
00dfe3ed push ebp
00dfe3ee mov ebp esp
00dfe3f0 push ecx
00dfe3f1 mov eax dword ptr [ebp + 8]
00dfe3f4 push ebx
00dfe3f5 push esi
00dfe3f6 mov esi dword ptr [ebp + 0xc]
00dfe3f9 push edi
00dfe3fa mov dword ptr [ebp - 4] eax
00dfe3fd mov edi ecx
00dfe3ff push 4
00dfe401 lea eax [esi + 8]
00dfe404 push eax
00dfe405 push 0x811c9dc5
00dfe40a call 0xdeb9f9
00dfe40f mov ebx dword ptr [edi + 0xc]
00dfe412 mov edx eax
00dfe414 and edx dword ptr [edi + 0x18]
00dfe417 add esp 0xc
00dfe41a cmp dword ptr [ebx + edx*8 + 4] esi
00dfe41e jne 0xdfe440
00dfe420 cmp dword ptr [ebx + edx*8] esi
00dfe423 jne 0xdfe437
00dfe425 mov eax dword ptr [edi + 4]
00dfe428 mov dword ptr [ebx + edx*8] eax
00dfe42b mov ecx dword ptr [edi + 0xc]
00dfe42e mov eax dword ptr [edi + 4]
00dfe431 mov dword ptr [ecx + edx*8 + 4] eax
00dfe435 jmp 0xdfe44a
00dfe437 mov eax dword ptr [esi + 4]
00dfe43a mov dword ptr [ebx + edx*8 + 4] eax
00dfe43e jmp 0xdfe44a
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
