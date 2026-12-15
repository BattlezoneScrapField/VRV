# FUN_00dfdb7e (0x1db7e)

- Ticket: T-522
- RVA: `0x1db7e` / VA: `0xdfdb7e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 98 bytes, decoded 98 bytes, 40 instructions
- Body SHA256: `0959a0984e85100f73aef57ae33e0938d558565613ca89ab2911dd2b5191a18b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-522-0x1db7e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1db7e.txt`

<!-- procedure-contracts: 0x1db7e -->

## Observed static contract
- Direct callees observed: 0xb9d9 (FUN_00deb9d9), 0xb814 (FUN_00deb814)
- Direct callers observed (2 total): 0x164ef9 (FUN_00f44e67), 0x165215 (FUN_00f4513b)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:12, call:3, pop:3, sub:1, cmp:1, jae:1, inc:1, add:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdeb9d9, 0xdfdbb9, 0x1185d8c, 0x1133360, 0xdeb814

## Supported behavioral claims
A 40-instruction body over 98 retained bytes with 2 observed direct callers. Mnemonic profile: mov:15, push:12, call:3, pop:3, sub:1, cmp:1, jae:1, inc:1, add:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb9d9 (FUN_00deb9d9), 0xb814 (FUN_00deb814). Direct callers (sample): 0x164ef9 (FUN_00f44e67), 0x165215 (FUN_00f4513b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1db7e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
00dfdb7e push ebp
00dfdb7f mov ebp esp
00dfdb81 push ecx
00dfdb82 push ebx
00dfdb83 push esi
00dfdb84 mov esi dword ptr [0x126d8d4]
00dfdb8a push edi
00dfdb8b push dword ptr [ebp + 0xc]
00dfdb8e mov eax dword ptr [esi + 4]
00dfdb91 mov edi dword ptr [eax]
00dfdb93 mov ebx dword ptr [edi + 4]
00dfdb96 push ebx
00dfdb97 push edi
00dfdb98 call 0xdeb9d9
00dfdb9d mov edx eax
00dfdb9f mov ecx 0xffffffe
00dfdba4 mov eax dword ptr [esi + 8]
00dfdba7 sub ecx eax
00dfdba9 cmp ecx 1
00dfdbac jae 0xdfdbb9
00dfdbae push 0x1185d8c
00dfdbb3 call dword ptr [0x1133360]
00dfdbb9 inc eax
00dfdbba mov ecx esi
00dfdbbc mov dword ptr [esi + 8] eax
00dfdbbf mov dword ptr [edi + 4] edx
00dfdbc2 mov dword ptr [ebx] edx
00dfdbc4 mov eax dword ptr [esi + 4]
00dfdbc7 mov eax dword ptr [eax]
00dfdbc9 push eax
00dfdbca add eax 8
00dfdbcd push eax
```

## Acceptance
The per-RVA result in [acceptance-t522.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t522.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-522` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
