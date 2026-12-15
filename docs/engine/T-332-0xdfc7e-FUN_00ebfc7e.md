# FUN_00ebfc7e (0xdfc7e)

- Ticket: T-332
- RVA: `0xdfc7e` / VA: `0xebfc7e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 24 instructions
- Body SHA256: `edc34be1ff9763fa49eaf9cda680711702921ed4514b5ce017f0d84c6121311e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xdfc7e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdfc7e.txt`

<!-- procedure-contracts: 0xdfc7e -->

## Observed static contract
- Direct callees observed: 0xdfc3f (FUN_00ebfc3f), 0xe6af8 (FUN_00ec6af8)
- Direct callers observed (1 total): 0x10e82 (FUN_00df0e7c)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111ef3e, 0x123c034, 0x118eb80, 0xebfc3f, 0xec6af8

## Supported behavioral claims
This body a 24-instruction body over 79 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xdfc3f (FUN_00ebfc3f), 0xe6af8 (FUN_00ec6af8). Direct callers (sample): 0x10e82 (FUN_00df0e7c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdfc7e; no runtime behavior is claimed.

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
00ebfc7e push ebp
00ebfc7f mov ebp esp
00ebfc81 push -1
00ebfc83 push 0x111ef3e
00ebfc88 mov eax dword ptr fs:[0]
00ebfc8e push eax
00ebfc8f push esi
00ebfc90 mov eax dword ptr [0x123c034]
00ebfc95 xor eax ebp
00ebfc97 push eax
00ebfc98 lea eax [ebp - 0xc]
00ebfc9b mov dword ptr fs:[0] eax
00ebfca1 mov esi ecx
00ebfca3 mov dword ptr [esi] 0x118eb80
00ebfca9 call 0xebfc3f
00ebfcae mov ecx esi
00ebfcb0 mov dword ptr [esi + 0x11c] 0x13
00ebfcba call 0xec6af8
00ebfcbf mov ecx dword ptr [ebp - 0xc]
00ebfcc2 mov dword ptr fs:[0] ecx
00ebfcc9 pop ecx
00ebfcca pop esi
00ebfccb leave
00ebfccc ret
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
