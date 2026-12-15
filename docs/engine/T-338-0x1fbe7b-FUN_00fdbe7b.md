# FUN_00fdbe7b (0x1fbe7b)

- Ticket: T-338
- RVA: `0x1fbe7b` / VA: `0xfdbe7b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 42 bytes, decoded 42 bytes, 16 instructions
- Body SHA256: `25d1f1b999944bc29e53cfd78b583eccf4be5782c281dbcc1b1d781506f3d4c8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1fbe7b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fbe7b.txt`

<!-- procedure-contracts: 0x1fbe7b -->

## Observed static contract
- Direct callees observed: 0x32dd5e (FUN_0110dd5e), 0x2052f6 (FUN_00fe52f6)
- Direct callers observed (1 total): 0x1fe339 (FUN_00fde31b)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:3, call:2, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x110dd5e, 0xfe52f6

## Supported behavioral claims
This body a 16-instruction body over 42 retained bytes with 1 observed direct callers. Mnemonic profile: push:5, mov:4, pop:3, call:2, lea:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x32dd5e (FUN_0110dd5e), 0x2052f6 (FUN_00fe52f6). Direct callers (sample): 0x1fe339 (FUN_00fde31b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fbe7b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00fdbe7b push ebp
00fdbe7c mov ebp esp
00fdbe7e push esi
00fdbe7f push dword ptr [ebp + 8]
00fdbe82 mov esi ecx
00fdbe84 mov edx 0xb0
00fdbe89 lea ecx [esi + 0x730]
00fdbe8f call 0x110dd5e
00fdbe94 pop ecx
00fdbe95 push dword ptr [ebp + 0xc]
00fdbe98 mov ecx esi
00fdbe9a push eax
00fdbe9b call 0xfe52f6
00fdbea0 pop esi
00fdbea1 pop ebp
00fdbea2 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
