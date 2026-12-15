# FUN_00e1cf5a (0x3cf5a)

- Ticket: T-337
- RVA: `0x3cf5a` / VA: `0xe1cf5a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 116 bytes, decoded 116 bytes, 45 instructions
- Body SHA256: `b623f2e036132d3f6dee75d04dc6a3f3ab6581ec91e4b68456e5018ab71348cd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x3cf5a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3cf5a.txt`

<!-- procedure-contracts: 0x3cf5a -->

## Observed static contract
- Direct callees observed: 0xb9f9 (_Fnv1a_append_bytes)
- Direct callers observed (2 total): 0x3cfec (FUN_00e1cfce), 0x238add (FUN_01018ab1)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:20, push:8, cmp:3, jmp:3, add:2, je:2, pop:2, call:1, and:1, jne:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0xdeb9f9, 0xe1cf9f, 0xe1cfa5, 0xe1cfc4, 0xe1cfc0, 0xe1cf96, 0xe1cfc6

## Supported behavioral claims
This body a 45-instruction body over 116 retained bytes with 2 observed direct callers. Mnemonic profile: mov:20, push:8, cmp:3, jmp:3, add:2, je:2, pop:2, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xb9f9 (_Fnv1a_append_bytes). Direct callers (sample): 0x3cfec (FUN_00e1cfce), 0x238add (FUN_01018ab1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3cf5a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 45 instructions)
```asm
00e1cf5a push ebp
00e1cf5b mov ebp esp
00e1cf5d push ecx
00e1cf5e push ecx
00e1cf5f mov eax dword ptr [ebp + 0xc]
00e1cf62 push esi
00e1cf63 mov esi dword ptr [ebp + 8]
00e1cf66 push edi
00e1cf67 push 4
00e1cf69 push eax
00e1cf6a push 0x811c9dc5
00e1cf6f mov dword ptr [ebp - 4] eax
00e1cf72 call 0xdeb9f9
00e1cf77 mov edi dword ptr [0xb6925ac]
00e1cf7d mov ecx eax
00e1cf7f and ecx dword ptr [0xb6925b8]
00e1cf85 add esp 0xc
00e1cf88 mov edx dword ptr [0xb6925a4]
00e1cf8e mov eax dword ptr [edi + ecx*8]
00e1cf91 add ecx ecx
00e1cf93 mov dword ptr [ebp - 8] ecx
00e1cf96 cmp dword ptr [edi + ecx*4] edx
00e1cf99 jne 0xe1cf9f
00e1cf9b mov ecx edx
00e1cf9d jmp 0xe1cfa5
00e1cf9f mov ecx dword ptr [edi + ecx*4 + 4]
00e1cfa3 mov ecx dword ptr [ecx]
00e1cfa5 cmp eax ecx
00e1cfa7 je 0xe1cfc4
00e1cfa9 mov edi dword ptr [ebp - 4]
00e1cfac mov ecx dword ptr [eax + 8]
00e1cfaf cmp ecx dword ptr [edi]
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
