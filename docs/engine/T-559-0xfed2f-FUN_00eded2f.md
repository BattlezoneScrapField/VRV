# FUN_00eded2f (0xfed2f)

- Ticket: T-559
- RVA: `0xfed2f` / VA: `0xeded2f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 30 bytes, decoded 30 bytes, 7 instructions
- Body SHA256: `c95fe2efa976a68527622254e7cc84d596def461f709e90331bb833f024dccd2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-559-0xfed2f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfed2f.txt`

<!-- procedure-contracts: 0xfed2f -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0xfea54 (FUN_00edea38), 0xff63b (FUN_00edf1b3), 0x100fcd (unnamed), 0x1012e7 (FUN_00ee129b)
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 1}`
- Mnemonic profile: mov:4, test:1, jne:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xeded42, 0xedea00

## Supported behavioral claims
A 7-instruction body over 30 retained bytes with 4 observed direct callers. Mnemonic profile: mov:4, test:1, jne:1, jmp:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): 0xfea54 (FUN_00edea38), 0xff63b (FUN_00edf1b3), 0x100fcd (unnamed), 0x1012e7 (FUN_00ee129b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfed2f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 7 instructions)
```asm
00eded2f mov eax dword ptr [0x12a2ec0]
00eded34 test dl dl
00eded36 jne 0xeded42
00eded38 mov byte ptr [eax + 0xe] 1
00eded3c mov byte ptr [eax + 0xcba] cl
00eded42 mov byte ptr [eax + 0x20b9] cl
00eded48 jmp 0xedea00
```

## Acceptance
The per-RVA result in [acceptance-t559.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t559.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-559` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
