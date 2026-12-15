# ~refcount_ptr<boost::exception_detail::error_info_container> (0x2b1038)

- Ticket: T-333
- RVA: `0x2b1038` / VA: `0x1091038`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 52 bytes, decoded 52 bytes, 17 instructions
- Body SHA256: `7b76c961ef96e48404ae0375900dbebfcce2beb1ce582b5ea51213b6fd86984e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x2b1038.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2b1038.txt`

<!-- procedure-contracts: 0x2b1038 -->

## Observed static contract
- Direct callees observed: 0x2b0cf1 (FUN_01090cf1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:5, xor:1, lea:1, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x112bc9c, 0x123c034, 0x1090cf1

## Supported behavioral claims
This body a 17-instruction body over 52 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:5, xor:1, lea:1, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x2b0cf1 (FUN_01090cf1). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2b1038; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
01091038 push ebp
01091039 mov ebp esp
0109103b push -1
0109103d push 0x112bc9c
01091042 mov eax dword ptr fs:[0]
01091048 push eax
01091049 mov eax dword ptr [0x123c034]
0109104e xor eax ebp
01091050 push eax
01091051 lea eax [ebp - 0xc]
01091054 mov dword ptr fs:[0] eax
0109105a call 0x1090cf1
0109105f mov ecx dword ptr [ebp - 0xc]
01091062 mov dword ptr fs:[0] ecx
01091069 pop ecx
0109106a leave
0109106b ret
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
