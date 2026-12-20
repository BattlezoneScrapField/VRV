# StartCockpitTimerUp (0xd617e)

- Ticket: T-605
- RVA: `0xd617e` / VA: `0xeb617e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 13 instructions
- Body SHA256: `60f1e4bb89910836749704fe99c51ff9eb3a3614390753e15c144e732eabf24e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd617e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd617e.txt`

<!-- procedure-contracts: 0xd617e -->

## Observed static contract
- Direct callees observed: 0x100e1 (FUN_00df00e1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_direct": 1}`
- Mnemonic profile: mov:9, push:1, call:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdf00e1, 0xdf0036

## Supported behavioral claims
A 13-instruction body over 55 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, push:1, call:1, pop:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_direct": 1}. Resolved callees (sample): 0x100e1 (FUN_00df00e1). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd617e; no runtime behavior is claimed.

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
00eb617e push ebp
00eb617f mov ebp esp
00eb6181 mov eax dword ptr [ebp + 8]
00eb6184 mov dword ptr [0x126ed64] eax
00eb6189 mov eax dword ptr [ebp + 0xc]
00eb618c mov dword ptr [0x126ed60] eax
00eb6191 mov eax dword ptr [ebp + 0x10]
00eb6194 mov dword ptr [0x126ed68] 0x3f800000
00eb619e mov dword ptr [0x126ed5c] eax
00eb61a3 mov byte ptr [0x126e1ca] 0
00eb61aa call 0xdf00e1
00eb61af pop ebp
00eb61b0 jmp 0xdf0036
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
