# FUN_010affe0 (0x2cffe0)

- Ticket: T-329
- RVA: `0x2cffe0` / VA: `0x10affe0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 237 bytes, decoded 237 bytes, 79 instructions
- Body SHA256: `ddf94895d690d31a8882603201cef1e69801e41d9471cf96c7b014e23bedd55e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x2cffe0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2cffe0.txt`

<!-- procedure-contracts: 0x2cffe0 -->

## Observed static contract
- Direct callees observed: 0x303260 (FUN_010e3260), 0x2de9c0 (FUN_010be9c0), 0x7458d (memset), 0x72e4c (__security_check_cookie), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 6, "returns": 2}`
- Mnemonic profile: mov:26, push:12, pop:8, call:6, cmp:5, xor:4, add:4, lea:3, je:3, jne:2, ret:2, sub:1
- SSE/FPU mnemonics: none
- Stack memory operands: 16
- Image immediates referenced: 0x123c034, 0x10e3260, 0x10be9c0, 0x10b0093, 0x10b008b, 0x10b006f, 0xe5458d, 0x10b00a9

## Supported behavioral claims
This body a 79-instruction body over 237 retained bytes with 0 observed direct callers. Mnemonic profile: mov:26, push:12, pop:8, call:6, cmp:5, xor:4, add:4, lea:3. Branch census: {"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 6, "returns": 2}. Resolved callees (sample): 0x303260 (FUN_010e3260), 0x2de9c0 (FUN_010be9c0), 0x7458d (memset), 0x72e4c (__security_check_cookie), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2cffe0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 79 instructions)
```asm
010affe0 push ebp
010affe1 mov ebp esp
010affe3 sub esp 0xe4
010affe9 mov eax dword ptr [0x123c034]
010affee xor eax ebp
010afff0 mov dword ptr [ebp - 4] eax
010afff3 push ebx
010afff4 push esi
010afff5 mov dword ptr [ebp - 0xe0] edx
010afffb mov eax ecx
010afffd push edi
010afffe lea edx [ebp - 0x70]
010b0001 mov dword ptr [ebp - 0xd4] eax
010b0007 mov dword ptr [ebp - 0x70] 0x68
010b000e call 0x10e3260
010b0013 push 0
010b0015 push 1
010b0017 push 0
010b0019 call 0x10be9c0
010b001e mov edi dword ptr [eax + 0x18]
010b0021 add eax 0x18
010b0024 mov dword ptr [ebp - 0xd8] eax
010b002a cmp edi dword ptr [eax + 4]
010b002d je 0x10b0093
010b002f nop
010b0030 mov ebx dword ptr [edi]
010b0032 mov esi dword ptr [ebx + 0x230]
010b0038 cmp esi dword ptr [ebx + 0x234]
010b003e je 0x10b008b
010b0040 mov eax dword ptr [esi]
010b0042 lea edx [ebp - 0xd0]
010b0048 mov dword ptr [ebp - 0xdc] eax
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
