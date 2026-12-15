# FUN_00e6dee0 (0x8dee0)

- Ticket: T-337
- RVA: `0x8dee0` / VA: `0xe6dee0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 36 instructions
- Body SHA256: `8dfa0c0906599c9268ba4b6e52ce9c479a4629b5e8b41915e1199583341f5b66`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x8dee0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x8dee0.txt`

<!-- procedure-contracts: 0x8dee0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x8ddc8 (FUN_00e6ddb0), 0x8dde7 (FUN_00e6ddb0)
- Branch census: `{"jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:12, cmp:6, push:3, shr:3, cmovbe:3, pop:3, ja:2, jbe:1, inc:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xe6df02, 0xe6df02, 0xe6df29, 0xe6def3

## Supported behavioral claims
This body a 36-instruction body over 79 retained bytes with 2 observed direct callers. Mnemonic profile: mov:12, cmp:6, push:3, shr:3, cmovbe:3, pop:3, ja:2, jbe:1. Branch census: {"jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x8ddc8 (FUN_00e6ddb0), 0x8dde7 (FUN_00e6ddb0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x8dee0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00e6dee0 push ebp
00e6dee1 mov ebp esp
00e6dee3 mov edx dword ptr [ebp + 0x10]
00e6dee6 mov eax dword ptr [ebp + 8]
00e6dee9 push esi
00e6deea mov esi dword ptr [ebp + 0xc]
00e6deed push edi
00e6deee mov edi 1
00e6def3 cmp esi 1
00e6def6 ja 0xe6df02
00e6def8 cmp eax 1
00e6defb ja 0xe6df02
00e6defd cmp edx 1
00e6df00 jbe 0xe6df29
00e6df02 mov ecx esi
00e6df04 inc edi
00e6df05 shr ecx 1
00e6df07 cmp esi 1
00e6df0a cmovbe ecx esi
00e6df0d mov esi ecx
00e6df0f mov ecx eax
00e6df11 shr ecx 1
00e6df13 cmp eax 1
00e6df16 cmovbe ecx eax
00e6df19 mov eax ecx
00e6df1b mov ecx edx
00e6df1d shr ecx 1
00e6df1f cmp edx 1
00e6df22 cmovbe ecx edx
00e6df25 mov edx ecx
00e6df27 jmp 0xe6def3
00e6df29 mov eax edi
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
