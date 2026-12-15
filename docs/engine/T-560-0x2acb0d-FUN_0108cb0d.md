# FUN_0108cb0d (0x2acb0d)

- Ticket: T-560
- RVA: `0x2acb0d` / VA: `0x108cb0d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 101 bytes, decoded 101 bytes, 37 instructions
- Body SHA256: `011940f87f5b580a9d44f8ad8071d66a8492f6afeaf9626ac295f9641013204e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-560-0x2acb0d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2acb0d.txt`

<!-- procedure-contracts: 0x2acb0d -->

## Observed static contract
- Direct callees observed: 0x47c94 (FUN_00e27c94)
- Direct callers observed (1 total): 0x2acbd0 (FUN_0108cbb0)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: push:10, mov:9, cmp:3, pop:3, xor:2, call:2, lea:1, jbe:1, je:1, add:1, inc:1, jb:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x112ba9d, 0x123c034, 0x108cb5c, 0x108cb56, 0x11cbd18, 0x1245d94, 0x108cb3a, 0xe27c94

## Supported behavioral claims
A 37-instruction body over 101 retained bytes with 1 observed direct caller. Mnemonic profile: push:10, mov:9, cmp:3, pop:3, xor:2, call:2, lea:1, jbe:1, je:1, add:1, inc:1, jb:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x47c94 (FUN_00e27c94). Direct callers (sample): 0x2acbd0 (FUN_0108cbb0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2acb0d; no runtime behavior is claimed.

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
0108cb0d push ebp
0108cb0e mov ebp esp
0108cb10 push -1
0108cb12 push 0x112ba9d
0108cb17 mov eax dword ptr fs:[0]
0108cb1d push eax
0108cb1e push esi
0108cb1f push edi
0108cb20 mov eax dword ptr [0x123c034]
0108cb25 xor eax ebp
0108cb27 push eax
0108cb28 lea eax [ebp - 0xc]
0108cb2b mov dword ptr fs:[0] eax
0108cb31 mov edi ecx
0108cb33 xor esi esi
0108cb35 cmp dword ptr [edi + 4] esi
0108cb38 jbe 0x108cb5c
0108cb3a mov eax dword ptr [edi]
0108cb3c cmp byte ptr [eax + esi*8 + 4] 0
0108cb41 je 0x108cb56
0108cb43 push 0x27
0108cb45 push 0x11cbd18
0108cb4a push dword ptr [eax + esi*8]
0108cb4d call dword ptr [0x1245d94]
0108cb53 add esp 0xc
0108cb56 inc esi
0108cb57 cmp esi dword ptr [edi + 4]
0108cb5a jb 0x108cb3a
0108cb5c mov ecx edi
0108cb5e call 0xe27c94
0108cb63 mov ecx dword ptr [ebp - 0xc]
0108cb66 mov dword ptr fs:[0] ecx
```

## Acceptance
The per-RVA result in [acceptance-t560.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t560.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-560` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
