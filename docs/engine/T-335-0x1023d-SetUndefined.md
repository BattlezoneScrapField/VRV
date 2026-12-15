# SetUndefined (0x1023d)

- Ticket: T-335
- RVA: `0x1023d` / VA: `0xdf023d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 39 bytes, decoded 39 bytes, 10 instructions
- Body SHA256: `df6993dfa9b315718986799c07317075cc44045b6cf3abe3fcfb565213009ad1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1023d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1023d.txt`

<!-- procedure-contracts: 0x1023d -->

## Observed static contract
- Direct callees observed: 0x292572 (FUN_01072572)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, add:1, push:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1246a50, 0x1246a54, 0x1246a58, 0x1246a3c, 0x1072572

## Supported behavioral claims
This body a 10-instruction body over 39 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, add:1, push:1, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x292572 (FUN_01072572). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1023d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00df023d mov eax dword ptr [0x1246a50]
00df0242 mov dword ptr [ecx] eax
00df0244 mov eax dword ptr [0x1246a54]
00df0249 mov dword ptr [ecx + 4] eax
00df024c mov ax word ptr [0x1246a58]
00df0252 mov word ptr [ecx + 8] ax
00df0256 add ecx 0x10
00df0259 push 0x1246a3c
00df025e call 0x1072572
00df0263 ret
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
