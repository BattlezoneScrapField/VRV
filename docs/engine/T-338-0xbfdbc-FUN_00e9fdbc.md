# FUN_00e9fdbc (0xbfdbc)

- Ticket: T-338
- RVA: `0xbfdbc` / VA: `0xe9fdbc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 42 bytes, decoded 42 bytes, 14 instructions
- Body SHA256: `12d465d0224946bda2e5c36a09e3ed13b8bbacf95b34c4b7fd7ba53e7f0233e1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xbfdbc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbfdbc.txt`

<!-- procedure-contracts: 0xbfdbc -->

## Observed static contract
- Direct callees observed: 0xe1be6 (FUN_00ec1be6)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, and:2, push:1, cmp:1, je:1, call:1, jmp:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe9fdcc, 0xec1be6, 0xe9fddc

## Supported behavioral claims
This body a 14-instruction body over 42 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, and:2, push:1, cmp:1, je:1, call:1, jmp:1, pop:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xe1be6 (FUN_00ec1be6). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbfdbc; no runtime behavior is claimed.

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
00e9fdbc push esi
00e9fdbd mov esi ecx
00e9fdbf cmp dword ptr [esi + 0x24] 9
00e9fdc3 je 0xe9fdcc
00e9fdc5 call 0xec1be6
00e9fdca jmp 0xe9fddc
00e9fdcc mov eax dword ptr [esi + 0x34]
00e9fdcf mov eax dword ptr [eax + 0x448]
00e9fdd5 mov dword ptr [esi + 0x40] eax
00e9fdd8 mov byte ptr [esi + 0x44] 0
00e9fddc and dword ptr [esi + 0x28] 0
00e9fde0 and dword ptr [esi + 0x2c] 0
00e9fde4 pop esi
00e9fde5 ret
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
