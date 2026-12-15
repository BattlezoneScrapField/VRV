# FUN_00fdfe82 (0x1ffe82)

- Ticket: T-457
- RVA: `0x1ffe82` / VA: `0xfdfe82`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 17 instructions
- Body SHA256: `262a6417daecec9e449e1b7a88c939dd4f79fe46036e3839cd1527e31464129d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-457-0x1ffe82.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ffe82.txt`

<!-- procedure-contracts: 0x1ffe82 -->

## Observed static contract
- Direct callees observed: 0x32dd5e (FUN_0110dd5e), 0x2052f6 (FUN_00fe52f6)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:6, pop:4, mov:3, call:2, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x110dd5e, 0xfe52f6

## Supported behavioral claims
This body a 17-instruction body over 40 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, pop:4, mov:3, call:2, lea:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x32dd5e (FUN_0110dd5e), 0x2052f6 (FUN_00fe52f6). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ffe82; no runtime behavior is claimed.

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
00fdfe82 push ebp
00fdfe83 mov ebp esp
00fdfe85 push esi
00fdfe86 push dword ptr [ebp + 8]
00fdfe89 mov esi ecx
00fdfe8b push 0x24
00fdfe8d pop edx
00fdfe8e lea ecx [esi + 0x730]
00fdfe94 call 0x110dd5e
00fdfe99 pop ecx
00fdfe9a push dword ptr [ebp + 0xc]
00fdfe9d mov ecx esi
00fdfe9f push eax
00fdfea0 call 0xfe52f6
00fdfea5 pop esi
00fdfea6 pop ebp
00fdfea7 ret 8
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
