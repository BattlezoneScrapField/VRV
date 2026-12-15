# FUN_00fdbb06 (0x1fbb06)

- Ticket: T-330
- RVA: `0x1fbb06` / VA: `0xfdbb06`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 160 bytes, decoded 160 bytes, 41 instructions
- Body SHA256: `f25d29299a624553f881fe22225d695dfbd1f49d7d7e4dcc46298012eeb7c631`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1fbb06.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fbb06.txt`

<!-- procedure-contracts: 0x1fbb06 -->

## Observed static contract
- Direct callees observed: 0x204c2f (FUN_00fe4c2f), 0x7458d (memset)
- Direct callers observed (7 total): 0x5711 (unnamed), 0x5764 (unnamed), 0x1f9fad (FUN_00fd9f9c), 0x1fe47b (FUN_00fde464), 0x1fe95d (FUN_00fde946), 0x20316b (FUN_00fe3154), 0x2037c5 (FUN_00fe37ae)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:18, push:11, pop:3, call:2, and:2, xor:1, lea:1, add:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xfe4c2f, 0x11b865c, 0xe5458d

## Supported behavioral claims
This body a 41-instruction body over 160 retained bytes with 7 observed direct callers. Mnemonic profile: mov:18, push:11, pop:3, call:2, and:2, xor:1, lea:1, add:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x204c2f (FUN_00fe4c2f), 0x7458d (memset). Direct callers (sample): 0x5711 (unnamed), 0x5764 (unnamed), 0x1f9fad (FUN_00fd9f9c), 0x1fe47b (FUN_00fde464), 0x1fe95d (FUN_00fde946), 0x20316b (FUN_00fe3154). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fbb06; no runtime behavior is claimed.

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
00fdbb06 push ebp
00fdbb07 mov ebp esp
00fdbb09 push ecx
00fdbb0a push ebx
00fdbb0b push esi
00fdbb0c push edi
00fdbb0d push ecx
00fdbb0e push dword ptr [ebp + 0xc]
00fdbb11 mov edi ecx
00fdbb13 push dword ptr [ebp + 8]
00fdbb16 mov dword ptr [ebp - 4] edi
00fdbb19 call 0xfe4c2f
00fdbb1e push 0xb0
00fdbb23 xor ebx ebx
00fdbb25 mov dword ptr [edi] 0x11b865c
00fdbb2b lea esi [edi + 0x730]
00fdbb31 push ebx
00fdbb32 push esi
00fdbb33 call 0xe5458d
00fdbb38 mov eax dword ptr [edi + 0x660]
00fdbb3e add esp 0xc
00fdbb41 and dword ptr [esi] ebx
00fdbb43 mov dword ptr [edi + 0x78c] eax
00fdbb49 mov dword ptr [edi + 0x734] 0x3f800000
00fdbb53 mov dword ptr [edi + 0x73c] 0x40a00000
00fdbb5d mov dword ptr [edi + 0x740] 0x3fc90fdb
00fdbb67 mov byte ptr [edi + 0x790] bl
00fdbb6d mov eax dword ptr [edi + 0x660]
00fdbb73 mov dword ptr [edi + 0x744] eax
00fdbb79 mov byte ptr [edi + 0x748] bl
00fdbb7f mov eax dword ptr [edi + 0x660]
00fdbb85 and dword ptr [edi + 0x738] ebx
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
