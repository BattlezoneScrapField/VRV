# GetVarItemInt (0xd5e06)

- Ticket: T-337
- RVA: `0xd5e06` / VA: `0xeb5e06`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 76 bytes, decoded 76 bytes, 30 instructions
- Body SHA256: `ef9d88c82238f319289b68d4310f7fc00a0b124aa06ff8abfcea57b6bad19cc0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xd5e06.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5e06.txt`

<!-- procedure-contracts: 0xd5e06 -->

## Observed static contract
- Direct callees observed: 0x32dd81 (FUN_0110dd81), 0x3335b6 (FUN_011135b6)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: pop:6, push:4, mov:4, cmp:3, xor:2, call:2, je:2, jmp:2, inc:1, jl:1, test:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x110dd81, 0xeb5e48, 0xeb5e17, 0x11135b6, 0xeb5e44, 0xeb5e44, 0x111426b, 0xeb5e4f

## Supported behavioral claims
This body a 30-instruction body over 76 retained bytes with 0 observed direct callers. Mnemonic profile: pop:6, push:4, mov:4, cmp:3, xor:2, call:2, je:2, jmp:2. Branch census: {"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x32dd81 (FUN_0110dd81), 0x3335b6 (FUN_011135b6). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5e06; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00eb5e06 push ebp
00eb5e07 mov ebp esp
00eb5e09 push esi
00eb5e0a xor esi esi
00eb5e0c push esi
00eb5e0d push dword ptr [ebp + 8]
00eb5e10 call 0x110dd81
00eb5e15 pop ecx
00eb5e16 pop ecx
00eb5e17 cmp eax dword ptr [esi*4 + 0x129b910]
00eb5e1e je 0xeb5e48
00eb5e20 inc esi
00eb5e21 cmp esi 0x180
00eb5e27 jl 0xeb5e17
00eb5e29 mov ecx dword ptr [ebp + 8]
00eb5e2c call 0x11135b6
00eb5e31 test eax eax
00eb5e33 je 0xeb5e44
00eb5e35 cmp dword ptr [eax + 0x1c] 2
00eb5e39 jne 0xeb5e44
00eb5e3b mov ecx eax
00eb5e3d pop esi
00eb5e3e pop ebp
00eb5e3f jmp 0x111426b
00eb5e44 xor eax eax
00eb5e46 jmp 0xeb5e4f
00eb5e48 mov eax dword ptr [esi*4 + 0x129b310]
00eb5e4f pop esi
00eb5e50 pop ebp
00eb5e51 ret
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
