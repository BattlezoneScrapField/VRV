# FUN_00e48eeb (0x68eeb)

- Ticket: T-322
- RVA: `0x68eeb` / VA: `0xe48eeb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 118 bytes, decoded 118 bytes, 37 instructions
- Body SHA256: `b55c5274817a0ff149969fe4ed6cf4c53188a3537cb9278a60923f1b1a413f46`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-322-0x68eeb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x68eeb.txt`

<!-- procedure-contracts: 0x68eeb -->

## Observed static contract
- Direct callees observed: 0x68d8a (FUN_00e48d8a), 0x120ed (FUN_00df20ed), 0x32f78a (FUN_0110f78a), 0x32f7af (FUN_0110f7af)
- Direct callers observed (2 total): 0x59500 (FUN_00e394fa), 0x9e432 (FUN_00e7e402)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:11, mov:10, call:4, lea:2, cmp:2, pop:2, xor:1, je:1, jne:1, leave:1, ret:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111bbc8, 0x123c034, 0xe48f1b, 0xe48f41, 0xe48d8a, 0x1135808, 0xdf20ed, 0x11ccfe4

## Supported behavioral claims
This body a 37-instruction body over 118 retained bytes with 2 observed direct callers. Mnemonic profile: push:11, mov:10, call:4, lea:2, cmp:2, pop:2, xor:1, je:1. Branch census: {"calls_direct": 4, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x68d8a (FUN_00e48d8a), 0x120ed (FUN_00df20ed), 0x32f78a (FUN_0110f78a), 0x32f7af (FUN_0110f7af). Direct callers (sample): 0x59500 (FUN_00e394fa), 0x9e432 (FUN_00e7e402). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x68eeb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
00e48eeb push ebp
00e48eec mov ebp esp
00e48eee push -1
00e48ef0 push 0x111bbc8
00e48ef5 mov eax dword ptr fs:[0]
00e48efb push eax
00e48efc push esi
00e48efd mov eax dword ptr [0x123c034]
00e48f02 xor eax ebp
00e48f04 push eax
00e48f05 lea eax [ebp - 0xc]
00e48f08 mov dword ptr fs:[0] eax
00e48f0e mov esi ecx
00e48f10 cmp byte ptr [esi] 0
00e48f13 je 0xe48f1b
00e48f15 cmp dword ptr [esi + 0x20] 0
00e48f19 jne 0xe48f41
00e48f1b call 0xe48d8a
00e48f20 mov eax 0x1135808
00e48f25 lea ecx [esi + 4]
00e48f28 mov dword ptr [esi + 0x40] eax
00e48f2b mov dword ptr [esi + 0x24] eax
00e48f2e call 0xdf20ed
00e48f33 mov ecx dword ptr [ebp - 0xc]
00e48f36 mov dword ptr fs:[0] ecx
00e48f3d pop ecx
00e48f3e pop esi
00e48f3f leave
00e48f40 ret
00e48f41 push 7
00e48f43 push 0x11ccfe4
00e48f48 push 0x61
```

## Acceptance
The per-RVA result in [acceptance-t322.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t322.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-322` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
