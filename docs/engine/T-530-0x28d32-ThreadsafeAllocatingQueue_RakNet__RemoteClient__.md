# ThreadsafeAllocatingQueue<RakNet::RemoteClient*> (0x28d32)

- Ticket: T-530
- RVA: `0x28d32` / VA: `0xe08d32`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 21 instructions
- Body SHA256: `b02dbc38af0bce8a052d87b934cf97148352b3641bce4006ae3c9a9e4c20bf82`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-530-0x28d32.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x28d32.txt`

<!-- procedure-contracts: 0x28d32 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (5 total): 0x2991cc (FUN_01079186), 0x2991d7 (FUN_01079186), 0x2991e2 (FUN_01079186), 0x2991ed (FUN_01079186), 0x2991f8 (FUN_01079186)
- Branch census: `{"calls_indirect": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:4, lea:2, call:2, pop:2, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1133134, 0x1133134

## Supported behavioral claims
A 21-instruction body over 56 retained bytes with 5 observed direct callers. Mnemonic profile: mov:9, push:4, lea:2, call:2, pop:2, xor:1, ret:1. Branch census: {"calls_indirect": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2991cc (FUN_01079186), 0x2991d7 (FUN_01079186), 0x2991e2 (FUN_01079186), 0x2991ed (FUN_01079186), 0x2991f8 (FUN_01079186). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x28d32; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00e08d32 push ebx
00e08d33 push edi
00e08d34 mov edi ecx
00e08d36 xor ebx ebx
00e08d38 lea eax [edi + 0x14]
00e08d3b mov dword ptr [edi + 8] ebx
00e08d3e push eax
00e08d3f mov dword ptr [edi + 0xc] ebx
00e08d42 mov dword ptr [edi + 0x10] 0x4000
00e08d49 call dword ptr [0x1133134]
00e08d4f lea eax [edi + 0x3c]
00e08d52 mov dword ptr [edi + 0x38] ebx
00e08d55 push eax
00e08d56 mov dword ptr [edi + 0x2c] ebx
00e08d59 mov dword ptr [edi + 0x30] ebx
00e08d5c mov dword ptr [edi + 0x34] ebx
00e08d5f call dword ptr [0x1133134]
00e08d65 mov eax edi
00e08d67 pop edi
00e08d68 pop ebx
00e08d69 ret
```

## Acceptance
The per-RVA result in [acceptance-t530.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t530.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-530` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
