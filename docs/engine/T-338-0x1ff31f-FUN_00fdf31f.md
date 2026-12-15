# FUN_00fdf31f (0x1ff31f)

- Ticket: T-338
- RVA: `0x1ff31f` / VA: `0xfdf31f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 38 bytes, decoded 38 bytes, 13 instructions
- Body SHA256: `019ead2cff39d9e1380027c06e0ff6276b01ed3c2b49713bf6acf5b856a4c35c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1ff31f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ff31f.txt`

<!-- procedure-contracts: 0x1ff31f -->

## Observed static contract
- Direct callees observed: 0x219bd7 (FUN_00ff9bd7), 0x1f0f74 (FUN_00fd0f74)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:5, push:3, call:2, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xff9bd7, 0xfd0f74

## Supported behavioral claims
This body a 13-instruction body over 38 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:3, call:2, pop:2, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x219bd7 (FUN_00ff9bd7), 0x1f0f74 (FUN_00fd0f74). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ff31f; no runtime behavior is claimed.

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
00fdf31f push ebp
00fdf320 mov ebp esp
00fdf322 push esi
00fdf323 mov esi ecx
00fdf325 mov ecx dword ptr [esi + 0x4c0]
00fdf32b call 0xff9bd7
00fdf330 push dword ptr [ebp + 8]
00fdf333 mov ecx esi
00fdf335 mov dword ptr [esi + 0x4c0] eax
00fdf33b call 0xfd0f74
00fdf340 pop esi
00fdf341 pop ebp
00fdf342 ret 4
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
