# FUN_00f9eaa3 (0x1beaa3)

- Ticket: T-313
- RVA: `0x1beaa3` / VA: `0xf9eaa3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 298 bytes, decoded 298 bytes, 87 instructions
- Body SHA256: `b8b78741a20920285fe6fba0b80283f30ecbda512624f6cd2f2701194b12e82e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-313-0x1beaa3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1beaa3.txt`

<!-- procedure-contracts: 0x1beaa3 -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2)
- Direct callers observed (1 total): 0x1d4f51 (FUN_00fb4ed9)
- Branch census: `{"calls_direct": 5, "calls_indirect": 3, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:24, push:13, call:8, jne:5, pop:5, and:4, cmp:4, test:3, add:3, movss:3, cvtps2pd:3, movsd:3
- SSE/FPU mnemonics: cvtps2pd, movsd, movss
- Stack memory operands: 6
- Image immediates referenced: 0xf9ebc6, 0xf9ebba, 0xf9eafd, 0xf9eafd, 0xf9ebb7, 0x11adab0, 0xf9eb29, 0xf9eb11

## Supported behavioral claims
This body a 87-instruction body over 298 retained bytes with 1 observed direct callers. Mnemonic profile: mov:24, push:13, call:8, jne:5, pop:5, and:4, cmp:4, test:3. Branch census: {"calls_direct": 5, "calls_indirect": 3, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2). Direct callers (sample): 0x1d4f51 (FUN_00fb4ed9). SSE/FPU mnemonics: cvtps2pd, movsd, movss. These are static observations from the retained linear decode of 0x1beaa3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 87 instructions)
```asm
00f9eaa3 push ebp
00f9eaa4 mov ebp esp
00f9eaa6 and esp 0xfffffff8
00f9eaa9 push ecx
00f9eaaa cmp byte ptr [0xb65cc03] 0
00f9eab1 push ebx
00f9eab2 push esi
00f9eab3 push edi
00f9eab4 je 0xf9ebc6
00f9eaba mov ebx dword ptr [0x126d8c4]
00f9eac0 mov byte ptr [0xb65cc03] 0
00f9eac7 mov esi dword ptr [ebx + 4]
00f9eaca jmp 0xf9ebba
00f9eacf mov eax dword ptr [edi]
00f9ead1 mov ecx edi
00f9ead3 call dword ptr [eax + 0xcc]
00f9ead9 test al al
00f9eadb jne 0xf9eafd
00f9eadd mov eax dword ptr [edi]
00f9eadf mov ecx edi
00f9eae1 call dword ptr [eax + 0xd4]
00f9eae7 test al al
00f9eae9 jne 0xf9eafd
00f9eaeb mov eax dword ptr [edi]
00f9eaed mov ecx edi
00f9eaef call dword ptr [eax + 0xd0]
00f9eaf5 test al al
00f9eaf7 je 0xf9ebb7
00f9eafd mov eax dword ptr [edi + 0x478]
00f9eb03 mov edx 0x11adab0
00f9eb08 add eax 0x28
00f9eb0b xor ecx ecx
```

## Acceptance
The per-RVA result in [acceptance-t313.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t313.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-313` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
