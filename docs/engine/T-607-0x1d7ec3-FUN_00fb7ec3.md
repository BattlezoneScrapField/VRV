# FUN_00fb7ec3 (0x1d7ec3)

- Ticket: T-607
- RVA: `0x1d7ec3` / VA: `0xfb7ec3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 60 bytes, decoded 60 bytes, 27 instructions
- Body SHA256: `392af0b87db6585df33136648845e6ff18fe7e4e26ecded50c9b5f2e7d2fe21c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1d7ec3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d7ec3.txt`

<!-- procedure-contracts: 0x1d7ec3 -->

## Observed static contract
- Direct callees observed: 0x1e0187 (FUN_00fc0187)
- Direct callers observed (1 total): 0x1d8041 (FUN_00fb7fd0)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "returns": 3}`
- Mnemonic profile: mov:5, pop:3, ret:3, cmp:2, jns:2, lea:2, push:1, jl:1, je:1, call:1, test:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfb7efb, 0xfb7efb, 0xfc0187, 0xfb7ee4, 0xfb7ef3

## Supported behavioral claims
A 27-instruction body over 60 retained bytes with 1 observed direct caller. Mnemonic profile: mov:5, pop:3, ret:3, cmp:2, jns:2, lea:2, push:1, jl:1, je:1, call:1, test:1, and:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "returns": 3}. Resolved callees (sample): 0x1e0187 (FUN_00fc0187). Direct callers (sample): 0x1d8041 (FUN_00fb7fd0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d7ec3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00fb7ec3 push esi
00fb7ec4 mov esi ecx
00fb7ec6 cmp esi 0x20
00fb7ec9 jl 0xfb7efb
00fb7ecb cmp dl 0xff
00fb7ece je 0xfb7efb
00fb7ed0 mov cl dl
00fb7ed2 call 0xfc0187
00fb7ed7 mov ecx eax
00fb7ed9 test ecx ecx
00fb7edb jns 0xfb7ee4
00fb7edd mov eax 0xa5a5a5a5
00fb7ee2 pop esi
00fb7ee3 ret
00fb7ee4 lea eax [esi - 0x20]
00fb7ee7 and eax 0x80000007
00fb7eec jns 0xfb7ef3
00fb7eee dec eax
00fb7eef or eax 0xfffffff8
00fb7ef2 inc eax
00fb7ef3 lea eax [eax + ecx*8]
00fb7ef6 add eax 0x20
00fb7ef9 pop esi
00fb7efa ret
00fb7efb mov eax esi
00fb7efd pop esi
00fb7efe ret
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
