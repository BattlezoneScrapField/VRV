# FUN_00e3bc5a (0x5bc5a)

- Ticket: T-337
- RVA: `0x5bc5a` / VA: `0xe3bc5a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 20 instructions
- Body SHA256: `56e8ae41687f5527ff7503ebcb88c61f06691f2c1e0db13f4d0813488c9fbab6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x5bc5a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5bc5a.txt`

<!-- procedure-contracts: 0x5bc5a -->

## Observed static contract
- Direct callees observed: 0x5cc8b (FUN_00e3cc8b)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:2, xor:2, pop:2, cmp:1, jne:1, jmp:1, call:1, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe3bc6e, 0xe3bc82, 0xe3cc8b, 0xe3bc80

## Supported behavioral claims
This body a 20-instruction body over 43 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, push:2, xor:2, pop:2, cmp:1, jne:1, jmp:1, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x5cc8b (FUN_00e3cc8b). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5bc5a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00e3bc5a push ebp
00e3bc5b mov ebp esp
00e3bc5d mov eax dword ptr [ebp + 8]
00e3bc60 push esi
00e3bc61 xor esi esi
00e3bc63 mov ecx dword ptr [eax + 0x68]
00e3bc66 cmp dword ptr [ecx] esi
00e3bc68 jne 0xe3bc6e
00e3bc6a xor eax eax
00e3bc6c jmp 0xe3bc82
00e3bc6e mov edx dword ptr [ebp + 0xc]
00e3bc71 mov ecx dword ptr [ecx + 0x1c]
00e3bc74 call 0xe3cc8b
00e3bc79 test eax eax
00e3bc7b je 0xe3bc80
00e3bc7d mov esi dword ptr [eax + 8]
00e3bc80 mov eax esi
00e3bc82 pop esi
00e3bc83 pop ebp
00e3bc84 ret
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
