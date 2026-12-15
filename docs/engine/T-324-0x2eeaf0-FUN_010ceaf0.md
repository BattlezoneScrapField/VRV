# FUN_010ceaf0 (0x2eeaf0)

- Ticket: T-324
- RVA: `0x2eeaf0` / VA: `0x10ceaf0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 38 bytes, decoded 38 bytes, 17 instructions
- Body SHA256: `242f4682ec9df575942fd30b2302695e71e2401f050c69066f6876b1822c45cc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-324-0x2eeaf0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2eeaf0.txt`

<!-- procedure-contracts: 0x2eeaf0 -->

## Observed static contract
- Direct callees observed: 0x72ea4 (free)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:3, mov:3, pop:2, xor:1, test:1, je:1, call:1, add:1, inc:1, cmp:1, jl:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x10ceb0d, 0xe52ea4, 0x10ceaf6

## Supported behavioral claims
This body a 17-instruction body over 38 retained bytes with 0 observed direct callers. Mnemonic profile: push:3, mov:3, pop:2, xor:1, test:1, je:1, call:1, add:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x72ea4 (free). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2eeaf0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
010ceaf0 push esi
010ceaf1 push edi
010ceaf2 mov edi ecx
010ceaf4 xor esi esi
010ceaf6 mov eax dword ptr [edi + esi*4]
010ceaf9 test eax eax
010ceafb je 0x10ceb0d
010ceafd push eax
010ceafe call 0xe52ea4
010ceb03 add esp 4
010ceb06 mov dword ptr [edi + esi*4] 0
010ceb0d inc esi
010ceb0e cmp esi 0x20
010ceb11 jl 0x10ceaf6
010ceb13 pop edi
010ceb14 pop esi
010ceb15 ret
```

## Acceptance
The per-RVA result in [acceptance-t324.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t324.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-324` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
