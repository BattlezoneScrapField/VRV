# FUN_00e15bea (0x35bea)

- Ticket: T-333
- RVA: `0x35bea` / VA: `0xe15bea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 29 instructions
- Body SHA256: `2ed83028d1af6ff4067816146ec89ae9131994ce1ddd437ed604317ea95fe425`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x35bea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x35bea.txt`

<!-- procedure-contracts: 0x35bea -->

## Observed static contract
- Direct callees observed: 0xb26e (FUN_00deb26e)
- Direct callers observed (1 total): 0x3591f (FUN_00e1586e)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:5, pop:5, imul:3, add:2, test:1, je:1, sub:1, cdq:1, idiv:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xe15c12, 0xdeb26e

## Supported behavioral claims
This body a 29-instruction body over 75 retained bytes with 1 observed direct callers. Mnemonic profile: mov:7, push:5, pop:5, imul:3, add:2, test:1, je:1, sub:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb26e (FUN_00deb26e). Direct callers (sample): 0x3591f (FUN_00e1586e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x35bea; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 29 instructions)
```asm
00e15bea push ebp
00e15beb mov ebp esp
00e15bed mov ecx dword ptr [0x16bb564]
00e15bf3 test ecx ecx
00e15bf5 je 0xe15c12
00e15bf7 mov eax dword ptr [0x16bb56c]
00e15bfc push esi
00e15bfd sub eax ecx
00e15bff push 0x28
00e15c01 cdq
00e15c02 pop esi
00e15c03 idiv esi
00e15c05 imul eax eax 0x28
00e15c08 push eax
00e15c09 push ecx
00e15c0a call 0xdeb26e
00e15c0f pop ecx
00e15c10 pop ecx
00e15c11 pop esi
00e15c12 imul eax dword ptr [ebp + 0xc] 0x28
00e15c16 mov ecx dword ptr [ebp + 8]
00e15c19 mov dword ptr [0x16bb564] ecx
00e15c1f add eax ecx
00e15c21 mov dword ptr [0x16bb568] eax
00e15c26 imul eax dword ptr [ebp + 0x10] 0x28
00e15c2a add eax ecx
00e15c2c mov dword ptr [0x16bb56c] eax
00e15c31 pop ebp
00e15c32 ret 0xc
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
