# moneypunct<> (0xd0ae3)

- Ticket: T-338
- RVA: `0xd0ae3` / VA: `0xeb0ae3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 33 bytes, decoded 33 bytes, 14 instructions
- Body SHA256: `c3f29a1652c5641dd2c0f5225ab076bd21047f66d223ca57b891a05fa565cb05`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xd0ae3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd0ae3.txt`

<!-- procedure-contracts: 0xd0ae3 -->

## Observed static contract
- Direct callees observed: 0xe6bc0 (FUN_00ec6bc0)
- Direct callers observed (1 total): 0xd0c30 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:5, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xec6bc0, 0x118c754

## Supported behavioral claims
This body a 14-instruction body over 33 retained bytes with 1 observed direct callers. Mnemonic profile: push:5, mov:5, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe6bc0 (FUN_00ec6bc0). Direct callers (sample): 0xd0c30 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd0ae3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00eb0ae3 push ebp
00eb0ae4 mov ebp esp
00eb0ae6 push ecx
00eb0ae7 push esi
00eb0ae8 push 0
00eb0aea push dword ptr [ebp + 8]
00eb0aed mov esi ecx
00eb0aef mov dword ptr [ebp - 4] esi
00eb0af2 call 0xec6bc0
00eb0af7 mov dword ptr [esi] 0x118c754
00eb0afd mov eax esi
00eb0aff pop esi
00eb0b00 leave
00eb0b01 ret 4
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
