# FUN_00ecdefe (0xedefe)

- Ticket: T-336
- RVA: `0xedefe` / VA: `0xecdefe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 81 bytes, decoded 81 bytes, 33 instructions
- Body SHA256: `d31c463bebbf904cfbaec982ae0c175e69ed8a0a995a6b1a3717caeb4b110582`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xedefe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xedefe.txt`

<!-- procedure-contracts: 0xedefe -->

## Observed static contract
- Direct callees observed: 0xee6c6 (FUN_00ece6c6), 0x32c88b (FUN_0110c88b), 0xb3a6 (FUN_00deb3a6), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (1 total): 0xf2292 (FUN_00ed227e)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:9, push:6, pop:5, call:4, je:3, test:2, cmp:2, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xecdf4d, 0xecdf3b, 0xecdf33, 0xece6c6, 0x110c88b, 0xecdf14, 0xdeb3a6, 0xe52e8d

## Supported behavioral claims
This body a 33-instruction body over 81 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:6, pop:5, call:4, je:3, test:2, cmp:2, jne:1. Branch census: {"calls_direct": 4, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0xee6c6 (FUN_00ece6c6), 0x32c88b (FUN_0110c88b), 0xb3a6 (FUN_00deb3a6), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0xf2292 (FUN_00ed227e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xedefe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 33 instructions)
```asm
00ecdefe push edi
00ecdeff mov edi dword ptr [0x126ab94]
00ecdf05 test edi edi
00ecdf07 je 0xecdf4d
00ecdf09 mov eax dword ptr [edi + 4]
00ecdf0c push esi
00ecdf0d mov esi dword ptr [eax]
00ecdf0f cmp esi eax
00ecdf11 je 0xecdf3b
00ecdf13 push ebx
00ecdf14 mov ebx dword ptr [esi + 0xc]
00ecdf17 test ebx ebx
00ecdf19 je 0xecdf33
00ecdf1b mov ecx ebx
00ecdf1d call 0xece6c6
00ecdf22 push ebx
00ecdf23 mov ecx 0x14b43a8
00ecdf28 call 0x110c88b
00ecdf2d mov edi dword ptr [0x126ab94]
00ecdf33 mov esi dword ptr [esi]
00ecdf35 cmp esi dword ptr [edi + 4]
00ecdf38 jne 0xecdf14
00ecdf3a pop ebx
00ecdf3b mov ecx edi
00ecdf3d call 0xdeb3a6
00ecdf42 push 0x20
00ecdf44 push edi
00ecdf45 call 0xe52e8d
00ecdf4a pop ecx
00ecdf4b pop ecx
00ecdf4c pop esi
00ecdf4d pop edi
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
