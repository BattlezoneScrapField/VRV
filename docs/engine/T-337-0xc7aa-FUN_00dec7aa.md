# FUN_00dec7aa (0xc7aa)

- Ticket: T-337
- RVA: `0xc7aa` / VA: `0xdec7aa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 111 bytes, decoded 111 bytes, 58 instructions
- Body SHA256: `daea8e9aa7b2f89b8f526bbd715455b3b320656f9019e9e36202cf9614b14462`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xc7aa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc7aa.txt`

<!-- procedure-contracts: 0xc7aa -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0xc30a (FUN_00dec2bc), 0xc31c (FUN_00dec2bc), 0xc335 (FUN_00dec2bc), 0xc34f (FUN_00dec2bc)
- Branch census: `{"calls_indirect": 3, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:28, push:10, pop:10, call:3, test:3, je:3, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xdec7d3, 0xdec814, 0xdec814

## Supported behavioral claims
This body a 58-instruction body over 111 retained bytes with 4 observed direct callers. Mnemonic profile: mov:28, push:10, pop:10, call:3, test:3, je:3, ret:1. Branch census: {"calls_indirect": 3, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xc30a (FUN_00dec2bc), 0xc31c (FUN_00dec2bc), 0xc335 (FUN_00dec2bc), 0xc34f (FUN_00dec2bc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc7aa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 58 instructions)
```asm
00dec7aa push ebp
00dec7ab mov ebp esp
00dec7ad push ebx
00dec7ae push esi
00dec7af push edi
00dec7b0 mov edi ecx
00dec7b2 mov esi edx
00dec7b4 push edi
00dec7b5 push esi
00dec7b6 call dword ptr [ebp + 0xc]
00dec7b9 pop ecx
00dec7ba pop ecx
00dec7bb test al al
00dec7bd je 0xdec7d3
00dec7bf mov eax dword ptr [edi]
00dec7c1 mov ecx dword ptr [esi]
00dec7c3 mov edx dword ptr [esi + 4]
00dec7c6 mov dword ptr [esi] eax
00dec7c8 mov eax dword ptr [edi + 4]
00dec7cb mov dword ptr [esi + 4] eax
00dec7ce mov dword ptr [edi] ecx
00dec7d0 mov dword ptr [edi + 4] edx
00dec7d3 mov ebx dword ptr [ebp + 8]
00dec7d6 push esi
00dec7d7 push ebx
00dec7d8 call dword ptr [ebp + 0xc]
00dec7db pop ecx
00dec7dc pop ecx
00dec7dd test al al
00dec7df je 0xdec814
00dec7e1 mov eax dword ptr [esi]
00dec7e3 mov ecx dword ptr [ebx]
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
