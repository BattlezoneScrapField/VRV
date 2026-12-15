# FUN_00fd37ee (0x1f37ee)

- Ticket: T-336
- RVA: `0x1f37ee` / VA: `0xfd37ee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 67 bytes, decoded 67 bytes, 16 instructions
- Body SHA256: `ed9d6e5fd68dde975926c1983939405425a91bb38b1e221b65ba5b70c9231c2c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1f37ee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f37ee.txt`

<!-- procedure-contracts: 0x1f37ee -->

## Observed static contract
- Direct callees observed: 0x219bd7 (FUN_00ff9bd7), 0x156c88 (FUN_00f36c88), 0x219bd7 (FUN_00ff9bd7), 0x156c88 (FUN_00f36c88)
- Direct callers observed (1 total): 0x140aa7 (FUN_00f20a3d)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: mov:9, call:4, push:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xff9bd7, 0xf36c88, 0xff9bd7, 0xf36c88

## Supported behavioral claims
This body a 16-instruction body over 67 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, call:4, push:1, pop:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x219bd7 (FUN_00ff9bd7), 0x156c88 (FUN_00f36c88), 0x219bd7 (FUN_00ff9bd7), 0x156c88 (FUN_00f36c88). Direct callers (sample): 0x140aa7 (FUN_00f20a3d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f37ee; no runtime behavior is claimed.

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
00fd37ee push esi
00fd37ef mov esi ecx
00fd37f1 mov ecx dword ptr [esi + 0xac]
00fd37f7 call 0xff9bd7
00fd37fc mov ecx eax
00fd37fe mov dword ptr [esi + 0xac] eax
00fd3804 call 0xf36c88
00fd3809 mov ecx dword ptr [esi + 0x15c]
00fd380f mov dword ptr [esi + 0xa4] eax
00fd3815 call 0xff9bd7
00fd381a mov ecx eax
00fd381c mov dword ptr [esi + 0x15c] eax
00fd3822 call 0xf36c88
00fd3827 mov dword ptr [esi + 0x154] eax
00fd382d pop esi
00fd382e ret 4
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
