# FUN_00dfc9aa (0x1c9aa)

- Ticket: T-335
- RVA: `0x1c9aa` / VA: `0xdfc9aa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 95 bytes, decoded 95 bytes, 41 instructions
- Body SHA256: `88661ec74de2f32908c0f07767f9a05055b14cedb133e492f6caead9a9d30084`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1c9aa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c9aa.txt`

<!-- procedure-contracts: 0x1c9aa -->

## Observed static contract
- Direct callees observed: 0x1cb45 (FUN_00dfcb45)
- Direct callers observed (13 total): 0x1c991 (FUN_00dfc942), 0x1cac6 (FUN_00dfca6a), 0x1cb2c (FUN_00dfcadd), 0x1cc45 (FUN_00dfcc01), 0x14eef2 (FUN_00f2eee5), 0x14ef1a (FUN_00f2ef0d), 0x14ef42 (FUN_00f2ef35), 0x14ef69 (FUN_00f2ef5c)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:12, push:6, cmp:5, je:3, lea:3, jmp:2, jne:2, add:2, pop:2, and:1, call:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xdfc9cf, 0xdfcb45, 0xdfca05, 0xdfca04, 0xdfc9fb, 0xdfc9dd, 0xdfca03, 0xdfc9ed

## Supported behavioral claims
This body a 41-instruction body over 95 retained bytes with 13 observed direct callers. Mnemonic profile: mov:12, push:6, cmp:5, je:3, lea:3, jmp:2, jne:2, add:2. Branch census: {"calls_direct": 1, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1cb45 (FUN_00dfcb45). Direct callers (sample): 0x1c991 (FUN_00dfc942), 0x1cac6 (FUN_00dfca6a), 0x1cb2c (FUN_00dfcadd), 0x1cc45 (FUN_00dfcc01), 0x14eef2 (FUN_00f2eee5), 0x14ef1a (FUN_00f2ef0d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c9aa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 41 instructions)
```asm
00dfc9aa push ebp
00dfc9ab mov ebp esp
00dfc9ad push ecx
00dfc9ae push ecx
00dfc9af mov edx ecx
00dfc9b1 cmp byte ptr [edx + 0x24] 0
00dfc9b5 je 0xdfc9cf
00dfc9b7 mov eax dword ptr [ebp + 8]
00dfc9ba lea ecx [edx + 0x18]
00dfc9bd and dword ptr [ebp - 8] 0
00dfc9c1 mov dword ptr [ebp - 4] eax
00dfc9c4 lea eax [ebp - 8]
00dfc9c7 push eax
00dfc9c8 call 0xdfcb45
00dfc9cd jmp 0xdfca05
00dfc9cf mov eax dword ptr [edx]
00dfc9d1 push esi
00dfc9d2 mov esi dword ptr [edx + 4]
00dfc9d5 cmp eax esi
00dfc9d7 je 0xdfca04
00dfc9d9 push edi
00dfc9da mov edi dword ptr [ebp + 8]
00dfc9dd lea ecx [eax + 8]
00dfc9e0 cmp dword ptr [eax + 4] edi
00dfc9e3 je 0xdfc9fb
00dfc9e5 mov eax ecx
00dfc9e7 cmp eax esi
00dfc9e9 jne 0xdfc9dd
00dfc9eb jmp 0xdfca03
00dfc9ed mov eax dword ptr [ecx]
00dfc9ef mov dword ptr [ecx - 8] eax
00dfc9f2 mov eax dword ptr [ecx + 4]
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
