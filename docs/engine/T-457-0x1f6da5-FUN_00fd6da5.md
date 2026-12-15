# FUN_00fd6da5 (0x1f6da5)

- Ticket: T-457
- RVA: `0x1f6da5` / VA: `0xfd6da5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 17 instructions
- Body SHA256: `88b4da391562dc6c3d44eeea3ceb9c30f40e836da3acb478b706b9f52a200f4a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-457-0x1f6da5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f6da5.txt`

<!-- procedure-contracts: 0x1f6da5 -->

## Observed static contract
- Direct callees observed: 0x32dd5e (FUN_0110dd5e), 0x2052f6 (FUN_00fe52f6)
- Direct callers observed (1 total): 0x1ff0c2 (FUN_00fdf0a4)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:6, pop:4, mov:3, call:2, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x110dd5e, 0xfe52f6

## Supported behavioral claims
This body a 17-instruction body over 40 retained bytes with 1 observed direct callers. Mnemonic profile: push:6, pop:4, mov:3, call:2, lea:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x32dd5e (FUN_0110dd5e), 0x2052f6 (FUN_00fe52f6). Direct callers (sample): 0x1ff0c2 (FUN_00fdf0a4). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f6da5; no runtime behavior is claimed.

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
00fd6da5 push ebp
00fd6da6 mov ebp esp
00fd6da8 push esi
00fd6da9 push dword ptr [ebp + 8]
00fd6dac mov esi ecx
00fd6dae push 0x64
00fd6db0 pop edx
00fd6db1 lea ecx [esi + 0x730]
00fd6db7 call 0x110dd5e
00fd6dbc pop ecx
00fd6dbd push dword ptr [ebp + 0xc]
00fd6dc0 mov ecx esi
00fd6dc2 push eax
00fd6dc3 call 0xfe52f6
00fd6dc8 pop esi
00fd6dc9 pop ebp
00fd6dca ret 8
```

## Acceptance
The per-RVA result in [acceptance-t457.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t457.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-457` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
