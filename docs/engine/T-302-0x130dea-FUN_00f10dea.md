# FUN_00f10dea (0x130dea)

- Ticket: T-302
- RVA: `0x130dea` / VA: `0xf10dea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 250 bytes, decoded 250 bytes, 50 instructions
- Body SHA256: `2b52222accdd4d1af58e6df4335639e092d2d82cd2ab570564eb1e8e7e97f7be`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-302-0x130dea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x130dea.txt`

<!-- procedure-contracts: 0x130dea -->

## Observed static contract
- Direct callees observed: 0x161030 (FUN_00f41030), 0x7458d (memset)
- Direct callers observed (1 total): 0x3c03 (unnamed)
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: mov:22, push:18, call:4, pop:2, xor:1, add:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x119b12c, 0xf41030, 0x119b140, 0xe5458d, 0x1199728, 0x1133958, 0x1199738, 0x1133958

## Supported behavioral claims
This body a 50-instruction body over 250 retained bytes with 1 observed direct callers. Mnemonic profile: mov:22, push:18, call:4, pop:2, xor:1, add:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0x161030 (FUN_00f41030), 0x7458d (memset). Direct callers (sample): 0x3c03 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x130dea; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 50 instructions)
```asm
00f10dea push ebp
00f10deb mov ebp esp
00f10ded push ecx
00f10dee push ebx
00f10def push edi
00f10df0 push 1
00f10df2 push 0x119b12c
00f10df7 mov edi 0x14dba20
00f10dfc push 0x424d4200
00f10e01 mov ecx edi
00f10e03 call 0xf41030
00f10e08 push 0xb8
00f10e0d xor ebx ebx
00f10e0f mov dword ptr [0x14dba20] 0x119b140
00f10e19 push ebx
00f10e1a push 0x14dff30
00f10e1f call 0xe5458d
00f10e24 push -1
00f10e26 push 0x1199728
00f10e2b push 0x40
00f10e2d push 0x14dff3c
00f10e32 mov dword ptr [0x14dd0f0] 0x1b
00f10e3c mov byte ptr [0x14dd0fe] 1
00f10e43 mov byte ptr [0x14dedbd] bl
00f10e49 mov dword ptr [0x14dd12c] ebx
00f10e4f mov dword ptr [0x14dff34] 0x40a00000
00f10e59 mov dword ptr [0x14dff38] 0x40a00000
00f10e63 mov dword ptr [0x14dff30] 0x42c80000
00f10e6d call dword ptr [0x1133958]
00f10e73 push -1
00f10e75 push 0x1199738
00f10e7a push 0x40
```

## Acceptance
The per-RVA result in [acceptance-t302.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t302.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-302` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
