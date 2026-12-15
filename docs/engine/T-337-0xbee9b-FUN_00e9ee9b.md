# FUN_00e9ee9b (0xbee9b)

- Ticket: T-337
- RVA: `0xbee9b` / VA: `0xe9ee9b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 24 instructions
- Body SHA256: `03c0344185326058637a72360e589cc94418b3684c9140c4c673a86431891835`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xbee9b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbee9b.txt`

<!-- procedure-contracts: 0xbee9b -->

## Observed static contract
- Direct callees observed: 0xbddac (FUN_00e9ddac), 0x13e098 (FUN_00f1e098)
- Direct callers observed (2 total): 0xeb0e (FUN_00deeb08), 0xfb45 (FUN_00defb39)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111d9e2, 0x123c034, 0x1188f30, 0xe9ddac, 0x119fd8c, 0xf1e098

## Supported behavioral claims
This body a 24-instruction body over 75 retained bytes with 2 observed direct callers. Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xbddac (FUN_00e9ddac), 0x13e098 (FUN_00f1e098). Direct callers (sample): 0xeb0e (FUN_00deeb08), 0xfb45 (FUN_00defb39). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbee9b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00e9ee9b push ebp
00e9ee9c mov ebp esp
00e9ee9e push -1
00e9eea0 push 0x111d9e2
00e9eea5 mov eax dword ptr fs:[0]
00e9eeab push eax
00e9eeac push esi
00e9eead mov eax dword ptr [0x123c034]
00e9eeb2 xor eax ebp
00e9eeb4 push eax
00e9eeb5 lea eax [ebp - 0xc]
00e9eeb8 mov dword ptr fs:[0] eax
00e9eebe mov esi ecx
00e9eec0 mov dword ptr [esi] 0x1188f30
00e9eec6 call 0xe9ddac
00e9eecb mov ecx esi
00e9eecd mov dword ptr [esi] 0x119fd8c
00e9eed3 call 0xf1e098
00e9eed8 mov ecx dword ptr [ebp - 0xc]
00e9eedb mov dword ptr fs:[0] ecx
00e9eee2 pop ecx
00e9eee3 pop esi
00e9eee4 leave
00e9eee5 ret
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
