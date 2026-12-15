# FUN_00e9af1b (0xbaf1b)

- Ticket: T-330
- RVA: `0xbaf1b` / VA: `0xe9af1b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 24 instructions
- Body SHA256: `44a054cb55d2528701c18bbf009d9770863fde7e59e58caeee56b7639fccfeea`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xbaf1b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbaf1b.txt`

<!-- procedure-contracts: 0xbaf1b -->

## Observed static contract
- Direct callees observed: 0xb8f5f (FUN_00e98f5f), 0x13e098 (FUN_00f1e098)
- Direct callers observed (1 total): 0xe78c (FUN_00dee786)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111d692, 0x123c034, 0x11885c0, 0xe98f5f, 0x11a64d8, 0xf1e098

## Supported behavioral claims
This body a 24-instruction body over 75 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xb8f5f (FUN_00e98f5f), 0x13e098 (FUN_00f1e098). Direct callers (sample): 0xe78c (FUN_00dee786). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbaf1b; no runtime behavior is claimed.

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
00e9af1b push ebp
00e9af1c mov ebp esp
00e9af1e push -1
00e9af20 push 0x111d692
00e9af25 mov eax dword ptr fs:[0]
00e9af2b push eax
00e9af2c push esi
00e9af2d mov eax dword ptr [0x123c034]
00e9af32 xor eax ebp
00e9af34 push eax
00e9af35 lea eax [ebp - 0xc]
00e9af38 mov dword ptr fs:[0] eax
00e9af3e mov esi ecx
00e9af40 mov dword ptr [esi] 0x11885c0
00e9af46 call 0xe98f5f
00e9af4b mov ecx esi
00e9af4d mov dword ptr [esi] 0x11a64d8
00e9af53 call 0xf1e098
00e9af58 mov ecx dword ptr [ebp - 0xc]
00e9af5b mov dword ptr fs:[0] ecx
00e9af62 pop ecx
00e9af63 pop esi
00e9af64 leave
00e9af65 ret
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
