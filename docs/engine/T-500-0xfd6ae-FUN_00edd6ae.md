# FUN_00edd6ae (0xfd6ae)

- Ticket: T-500
- RVA: `0xfd6ae` / VA: `0xedd6ae`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 110 bytes, decoded 110 bytes, 30 instructions
- Body SHA256: `a2df1ae22d4b3e72c004142bbe5295ffd7de1525d1b112010259c56db3fc91af`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-500-0xfd6ae.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfd6ae.txt`

<!-- procedure-contracts: 0xfd6ae -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (10 total): 0xfc3c2 (FUN_00edc370), 0xfcd3a (FUN_00edccfb), 0xfd0ab (FUN_00edd055), 0xfd1d4 (FUN_00edd055), 0xfd5b1 (FUN_00edd4be), 0xfd7b4 (FUN_00edd74d), 0xfd7ce (FUN_00edd74d), 0xfd7e2 (FUN_00edd7e2)
- Branch census: `{"calls_indirect": 4, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:11, je:4, call:4, push:4, test:3, cmp:1, xor:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xedd6d9, 0xedd6d9, 0x1133c2c, 0x1133c38, 0xedd704, 0xedd71a

## Supported behavioral claims
A 30-instruction body over 110 retained bytes with 10 observed direct callers. Mnemonic profile: mov:11, je:4, call:4, push:4, test:3, cmp:1, xor:1, pop:1, ret:1. Branch census: {"calls_indirect": 4, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xfc3c2 (FUN_00edc370), 0xfcd3a (FUN_00edccfb), 0xfd0ab (FUN_00edd055), 0xfd1d4 (FUN_00edd055), 0xfd5b1 (FUN_00edd4be), 0xfd7b4 (FUN_00edd74d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfd6ae; no runtime behavior is claimed.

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
00edd6ae mov ecx dword ptr [0x65ff494]
00edd6b4 test ecx ecx
00edd6b6 je 0xedd6d9
00edd6b8 cmp dword ptr [0x65ff444] 0
00edd6bf je 0xedd6d9
00edd6c1 call dword ptr [0x1133c2c]
00edd6c7 push dword ptr [0x65ff494]
00edd6cd mov ecx dword ptr [0x65ff444]
00edd6d3 call dword ptr [0x1133c38]
00edd6d9 mov ecx dword ptr [0x6780214]
00edd6df push esi
00edd6e0 xor esi esi
00edd6e2 mov dword ptr [0x65ff494] esi
00edd6e8 mov dword ptr [0x65ff4e4] esi
00edd6ee mov dword ptr [0x65ffc6c] esi
00edd6f4 test ecx ecx
00edd6f6 je 0xedd704
00edd6f8 mov eax dword ptr [ecx]
00edd6fa push ecx
00edd6fb call dword ptr [eax + 8]
00edd6fe mov dword ptr [0x6780214] esi
00edd704 mov ecx dword ptr [0x67801c4]
00edd70a test ecx ecx
00edd70c je 0xedd71a
00edd70e mov eax dword ptr [ecx]
00edd710 push ecx
00edd711 call dword ptr [eax + 8]
00edd714 mov dword ptr [0x67801c4] esi
00edd71a pop esi
00edd71b ret
```

## Acceptance
The per-RVA result in [acceptance-t500.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t500.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-500` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
