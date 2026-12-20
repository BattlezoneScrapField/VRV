# EnableHighTPS (0xd424e)

- Ticket: T-604
- RVA: `0xd424e` / VA: `0xeb424e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 38 bytes, decoded 38 bytes, 11 instructions
- Body SHA256: `17009e31c0ecebbf199c6e4331cf6f8742f5d9220936af11e89dc005a4bc998f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd424e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd424e.txt`

<!-- procedure-contracts: 0xd424e -->

## Observed static contract
- Direct callees observed: 0x222c41 (FUN_01002c41)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:2, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1002c41

## Supported behavioral claims
A 11-instruction body over 38 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:2, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x222c41 (FUN_01002c41). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd424e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00eb424e push ebp
00eb424f mov ebp esp
00eb4251 mov ecx dword ptr [0x12a8e18]
00eb4257 push dword ptr [ecx + 0xbc]
00eb425d call 0x1002c41
00eb4262 mov eax dword ptr [0x12a8e18]
00eb4267 mov ecx dword ptr [eax + 0xbc]
00eb426d mov eax dword ptr [ebp + 8]
00eb4270 mov dword ptr [eax] ecx
00eb4272 pop ebp
00eb4273 ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
