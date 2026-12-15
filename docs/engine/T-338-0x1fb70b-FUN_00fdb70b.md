# FUN_00fdb70b (0x1fb70b)

- Ticket: T-338
- RVA: `0x1fb70b` / VA: `0xfdb70b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 16 instructions
- Body SHA256: `a798ad00eedf74dce290a6f1aef3a34e538de96df901579fbf2e6769854f5fd9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1fb70b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fb70b.txt`

<!-- procedure-contracts: 0x1fb70b -->

## Observed static contract
- Direct callees observed: 0x219bd7 (FUN_00ff9bd7), 0x219bd7 (FUN_00ff9bd7), 0x1f0f74 (FUN_00fd0f74)
- Direct callers observed (1 total): 0x1fdb21 (FUN_00fddaee)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: mov:7, push:3, call:3, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xff9bd7, 0xff9bd7, 0xfd0f74

## Supported behavioral claims
This body a 16-instruction body over 55 retained bytes with 1 observed direct callers. Mnemonic profile: mov:7, push:3, call:3, pop:2, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x219bd7 (FUN_00ff9bd7), 0x219bd7 (FUN_00ff9bd7), 0x1f0f74 (FUN_00fd0f74). Direct callers (sample): 0x1fdb21 (FUN_00fddaee). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fb70b; no runtime behavior is claimed.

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
00fdb70b push ebp
00fdb70c mov ebp esp
00fdb70e push esi
00fdb70f mov esi ecx
00fdb711 mov ecx dword ptr [esi + 0x4c8]
00fdb717 call 0xff9bd7
00fdb71c mov ecx dword ptr [esi + 0x4b0]
00fdb722 mov dword ptr [esi + 0x4c8] eax
00fdb728 call 0xff9bd7
00fdb72d push dword ptr [ebp + 8]
00fdb730 mov ecx esi
00fdb732 mov dword ptr [esi + 0x4b0] eax
00fdb738 call 0xfd0f74
00fdb73d pop esi
00fdb73e pop ebp
00fdb73f ret 4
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
