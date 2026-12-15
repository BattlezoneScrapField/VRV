# FUN_00e2eea0 (0x4eea0)

- Ticket: T-336
- RVA: `0x4eea0` / VA: `0xe2eea0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 122 bytes, decoded 122 bytes, 57 instructions
- Body SHA256: `55d9fd7864b98a4a5714d3761c2deb9e5642e7aafeee29ecd9bb71175aa9fa42`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x4eea0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4eea0.txt`

<!-- procedure-contracts: 0x4eea0 -->

## Observed static contract
- Direct callees observed: 0x7457b (memmove)
- Direct callers observed (5 total): 0x4ef48 (FUN_00e2ef20), 0x4f09b (FUN_00e2efe0), 0x2c975d (FUN_010a9660), 0x2ca012 (FUN_010a9fb0), 0x2cb229 (FUN_010ab160)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:22, push:7, cmp:6, pop:4, sub:3, lea:3, je:2, jge:2, add:2, nop:1, call:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0xe2ef16, 0xe2ef15, 0xe2eee5, 0xe5457b, 0xe2ef09, 0xe2ef07, 0xe2eef4, 0xe2eec0

## Supported behavioral claims
This body a 57-instruction body over 122 retained bytes with 5 observed direct callers. Mnemonic profile: mov:22, push:7, cmp:6, pop:4, sub:3, lea:3, je:2, jge:2. Branch census: {"calls_direct": 1, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x7457b (memmove). Direct callers (sample): 0x4ef48 (FUN_00e2ef20), 0x4f09b (FUN_00e2efe0), 0x2c975d (FUN_010a9660), 0x2ca012 (FUN_010a9fb0), 0x2cb229 (FUN_010ab160). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4eea0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 57 instructions)
```asm
00e2eea0 push ebp
00e2eea1 mov ebp esp
00e2eea3 sub esp 8
00e2eea6 mov eax edx
00e2eea8 mov dword ptr [ebp - 4] ecx
00e2eeab mov dword ptr [ebp - 8] eax
00e2eeae cmp ecx eax
00e2eeb0 je 0xe2ef16
00e2eeb2 push esi
00e2eeb3 lea esi [ecx + 4]
00e2eeb6 cmp esi eax
00e2eeb8 je 0xe2ef15
00e2eeba push ebx
00e2eebb push edi
00e2eebc nop dword ptr [eax]
00e2eec0 mov edi dword ptr [esi]
00e2eec2 mov ebx esi
00e2eec4 mov eax dword ptr [ecx]
00e2eec6 mov edx dword ptr [edi]
00e2eec8 cmp edx dword ptr [eax]
00e2eeca jge 0xe2eee5
00e2eecc mov eax esi
00e2eece sub eax ecx
00e2eed0 push eax
00e2eed1 push ecx
00e2eed2 lea eax [ecx + 4]
00e2eed5 push eax
00e2eed6 call 0xe5457b
00e2eedb mov ecx dword ptr [ebp - 4]
00e2eede add esp 0xc
00e2eee1 mov dword ptr [ecx] edi
00e2eee3 jmp 0xe2ef09
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
