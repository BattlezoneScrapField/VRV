# FUN_00ffa1cf (0x21a1cf)

- Ticket: T-465
- RVA: `0x21a1cf` / VA: `0xffa1cf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 13 instructions
- Body SHA256: `667b6871bae2a4ad78e65f1cad6340e0b96f603cace311ebc64a1519b843de03`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-465-0x21a1cf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21a1cf.txt`

<!-- procedure-contracts: 0x21a1cf -->

## Observed static contract
- Direct callees observed: 0x32e4da (FUN_0110e4da), 0x32e538 (FUN_0110e538)
- Direct callers observed (1 total): 0x21aa24 (FUN_00ffaa19)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:3, call:2, cmp:1, jne:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xffa1ea, 0x1000000, 0x110e4da, 0x11bd9e8, 0x110e538

## Supported behavioral claims
This body a 13-instruction body over 46 retained bytes with 1 observed direct callers. Mnemonic profile: push:4, mov:3, call:2, cmp:1, jne:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x32e4da (FUN_0110e4da), 0x32e538 (FUN_0110e538). Direct callers (sample): 0x21aa24 (FUN_00ffaa19). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21a1cf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00ffa1cf cmp dword ptr [0x16bb684] 0
00ffa1d6 push esi
00ffa1d7 mov esi 0x16bb684
00ffa1dc jne 0xffa1ea
00ffa1de push 0x1000000
00ffa1e3 mov ecx esi
00ffa1e5 call 0x110e4da
00ffa1ea push 0x2b1
00ffa1ef push 0x11bd9e8
00ffa1f4 mov ecx esi
00ffa1f6 call 0x110e538
00ffa1fb pop esi
00ffa1fc ret
```

## Acceptance
The per-RVA result in [acceptance-t465.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t465.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-465` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
