# FUN_00e3c9fd (0x5c9fd)

- Ticket: T-621
- RVA: `0x5c9fd` / VA: `0xe3c9fd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 111 bytes, decoded 111 bytes, 33 instructions
- Body SHA256: `36b53c9801546c1e742bcc6872ac2a3c8b97289ece6e8544a165a3a64425621c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-621-0x5c9fd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5c9fd.txt`

<!-- procedure-contracts: 0x5c9fd -->

## Observed static contract
- Direct callees observed: 0x63a02 (FUN_00e43a02)
- Direct callers observed (1 total): 0x5c9e9 (FUN_00e3c997)
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:11, push:5, call:3, add:2, cmp:2, je:2, pop:2, lea:1, xor:1, test:1, inc:1, jl:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11335f8, 0xe3ca37, 0xe43a02, 0x12593a0, 0xe3ca6a, 0xe3ca3f

## Supported behavioral claims
A 33-instruction body over 111 retained bytes with 1 observed direct caller. Mnemonic profile: mov:11, push:5, call:3, add:2, cmp:2, je:2, pop:2, lea:1, xor:1, test:1, inc:1, jl:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x63a02 (FUN_00e43a02). Direct callers (sample): 0x5c9e9 (FUN_00e3c997). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5c9fd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 33 instructions)
```asm
00e3c9fd push esi
00e3c9fe mov esi ecx
00e3ca00 push 0x1c
00e3ca02 push esi
00e3ca03 push 0xb6d7a30
00e3ca08 call dword ptr [0x11335f8]
00e3ca0e mov edx dword ptr [esi]
00e3ca10 add esp 0xc
00e3ca13 cmp dword ptr [0xb6d7a58] 0
00e3ca1a mov eax dword ptr [esi + 4]
00e3ca1d mov dword ptr [0xb6e1f48] eax
00e3ca22 lea eax [edx + edx]
00e3ca25 mov dword ptr [0xb6e1f40] edx
00e3ca2b mov dword ptr [0xb6e1f44] eax
00e3ca30 je 0xe3ca37
00e3ca32 call 0xe43a02
00e3ca37 xor esi esi
00e3ca39 mov dword ptr [0xb6d7a58] esi
00e3ca3f mov eax dword ptr [0xb6e1f48]
00e3ca44 add eax 0xb
00e3ca47 push eax
00e3ca48 call dword ptr [0x12593a0]
00e3ca4e pop ecx
00e3ca4f test eax eax
00e3ca51 je 0xe3ca6a
00e3ca53 mov ecx dword ptr [0xb6d7a58]
00e3ca59 inc esi
00e3ca5a mov dword ptr [eax + 4] ecx
00e3ca5d mov dword ptr [0xb6d7a58] eax
00e3ca62 cmp esi 0xc8
00e3ca68 jl 0xe3ca3f
00e3ca6a pop esi
```

## Acceptance
The per-RVA result in [acceptance-t621.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t621.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-621` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
