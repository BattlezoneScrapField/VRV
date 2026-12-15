# FUN_00e1e8db (0x3e8db)

- Ticket: T-333
- RVA: `0x3e8db` / VA: `0xe1e8db`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 89 bytes, decoded 89 bytes, 38 instructions
- Body SHA256: `f4e5f6722e45ee3ad529e0dd2a71c5902a4e0b951787e3fcbaf52d016af4c1d4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x3e8db.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3e8db.txt`

<!-- procedure-contracts: 0x3e8db -->

## Observed static contract
- Direct callees observed: 0xb26e (FUN_00deb26e), 0xb26e (FUN_00deb26e)
- Direct callers observed (3 total): 0x3e742 (FUN_00e1e71c), 0x254302 (FUN_010342f6), 0x25d488 (FUN_0103d431)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:6, mov:6, pop:6, jne:3, and:3, jmp:2, test:2, cmp:2, je:2, call:2, sub:1, dec:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe1e8ef, 0xe1e8ef, 0xe1e8e3, 0xe1e90f, 0xe1e90f, 0xdeb26e, 0xe1e8f9, 0xe1e92a

## Supported behavioral claims
This body a 38-instruction body over 89 retained bytes with 3 observed direct callers. Mnemonic profile: push:6, mov:6, pop:6, jne:3, and:3, jmp:2, test:2, cmp:2. Branch census: {"calls_direct": 2, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xb26e (FUN_00deb26e), 0xb26e (FUN_00deb26e). Direct callers (sample): 0x3e742 (FUN_00e1e71c), 0x254302 (FUN_010342f6), 0x25d488 (FUN_0103d431). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3e8db; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 38 instructions)
```asm
00e1e8db push esi
00e1e8dc mov esi ecx
00e1e8de mov eax dword ptr [esi + 0x10]
00e1e8e1 jmp 0xe1e8ef
00e1e8e3 sub eax 1
00e1e8e6 mov dword ptr [esi + 0x10] eax
00e1e8e9 jne 0xe1e8ef
00e1e8eb and dword ptr [esi + 0xc] 0
00e1e8ef test eax eax
00e1e8f1 jne 0xe1e8e3
00e1e8f3 push edi
00e1e8f4 mov edi dword ptr [esi + 8]
00e1e8f7 jmp 0xe1e90f
00e1e8f9 mov eax dword ptr [esi + 4]
00e1e8fc dec edi
00e1e8fd cmp dword ptr [eax + edi*4] 0
00e1e901 je 0xe1e90f
00e1e903 push 0x24
00e1e905 push dword ptr [eax + edi*4]
00e1e908 call 0xdeb26e
00e1e90d pop ecx
00e1e90e pop ecx
00e1e90f test edi edi
00e1e911 jne 0xe1e8f9
00e1e913 cmp dword ptr [esi + 4] edi
00e1e916 pop edi
00e1e917 je 0xe1e92a
00e1e919 mov eax dword ptr [esi + 8]
00e1e91c shl eax 2
00e1e91f push eax
00e1e920 push dword ptr [esi + 4]
00e1e923 call 0xdeb26e
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
