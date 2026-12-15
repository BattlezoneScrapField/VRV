# FUN_00fb4fbb (0x1d4fbb)

- Ticket: T-524
- RVA: `0x1d4fbb` / VA: `0xfb4fbb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 99 bytes, decoded 99 bytes, 30 instructions
- Body SHA256: `e2708cc720cc61cfd03364b981492b12d563a342fffeeaa83990a57d3917fd4d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-524-0x1d4fbb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d4fbb.txt`

<!-- procedure-contracts: 0x1d4fbb -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (5 total): 0x22dec (FUN_00e02d93), 0x11938e (unnamed), 0x11b42c (FUN_00efb373), 0x11b4b6 (FUN_00efb373), 0x1eca4d (FUN_00fcc91e)
- Branch census: `{"jumps_conditional": 6, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:7, cmp:6, jne:4, and:3, push:2, je:2, jmp:2, pop:2, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfb5006, 0xfb5006, 0xfb4ff6, 0x123d730, 0xfb4fef, 0xfb501b, 0xfb501b, 0x123d730

## Supported behavioral claims
A 30-instruction body over 99 retained bytes with 5 observed direct callers. Mnemonic profile: mov:7, cmp:6, jne:4, and:3, push:2, je:2, jmp:2, pop:2, add:1, ret:1. Branch census: {"jumps_conditional": 6, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x22dec (FUN_00e02d93), 0x11938e (unnamed), 0x11b42c (FUN_00efb373), 0x11b4b6 (FUN_00efb373), 0x1eca4d (FUN_00fcc91e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d4fbb; no runtime behavior is claimed.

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
00fb4fbb push esi
00fb4fbc mov esi ecx
00fb4fbe and esi 0x1ff
00fb4fc4 push edi
00fb4fc5 mov edi dword ptr [0x129aa24]
00fb4fcb add esi esi
00fb4fcd cmp dword ptr [edi + esi*8] ecx
00fb4fd0 jne 0xfb5006
00fb4fd2 cmp byte ptr [edi + esi*8 + 0xc] 0
00fb4fd7 je 0xfb5006
00fb4fd9 cmp dword ptr [edi + esi*8 + 4] edx
00fb4fdd jne 0xfb4ff6
00fb4fdf cmp dword ptr [0x123d730] 0
00fb4fe6 je 0xfb4fef
00fb4fe8 cmp dword ptr [edi + esi*8 + 8] 0
00fb4fed jne 0xfb501b
00fb4fef and dword ptr [edi + esi*8 + 8] 0
00fb4ff4 jmp 0xfb501b
00fb4ff6 cmp dword ptr [0x123d730] 0
00fb4ffd jne 0xfb501b
00fb4fff and dword ptr [edi + esi*8 + 8] 0
00fb5004 jmp 0xfb5012
00fb5006 mov eax dword ptr [0x123d730]
00fb500b mov dword ptr [edi + esi*8] ecx
00fb500e mov dword ptr [edi + esi*8 + 8] eax
00fb5012 mov byte ptr [edi + esi*8 + 0xc] 1
00fb5017 mov dword ptr [edi + esi*8 + 4] edx
00fb501b pop edi
00fb501c pop esi
00fb501d ret
```

## Acceptance
The per-RVA result in [acceptance-t524.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t524.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-524` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
