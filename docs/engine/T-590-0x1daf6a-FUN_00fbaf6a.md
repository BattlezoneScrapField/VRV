# FUN_00fbaf6a (0x1daf6a)

- Ticket: T-590
- RVA: `0x1daf6a` / VA: `0xfbaf6a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 11 instructions
- Body SHA256: `1c7f77cc154401af283253b2b0b732bbbce2703fa8d67a31aaebfcdafbbf27a6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-590-0x1daf6a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1daf6a.txt`

<!-- procedure-contracts: 0x1daf6a -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x1da592 (FUN_00fba4f9), 0x1dc53e (FUN_00fbc4c2), 0x1dcc1b (FUN_00fbcbef)
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:1, cmp:1, ja:1, imul:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfbaf88

## Supported behavioral claims
A 11-instruction body over 34 retained bytes with 3 observed direct callers. Mnemonic profile: mov:5, push:1, cmp:1, ja:1, imul:1, pop:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1da592 (FUN_00fba4f9), 0x1dc53e (FUN_00fbc4c2), 0x1dcc1b (FUN_00fbcbef). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1daf6a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00fbaf6a push ebp
00fbaf6b mov ebp esp
00fbaf6d mov eax dword ptr [ebp + 8]
00fbaf70 cmp eax 0xf
00fbaf73 ja 0xfbaf88
00fbaf75 mov ecx dword ptr [ecx + 0x1f0]
00fbaf7b imul edx eax 0x3e010
00fbaf81 mov eax dword ptr [ebp + 0xc]
00fbaf84 mov dword ptr [edx + ecx + 4] eax
00fbaf88 pop ebp
00fbaf89 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t590.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t590.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-590` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
