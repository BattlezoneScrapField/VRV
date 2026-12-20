# GiveWeapon (0xd7ac7)

- Ticket: T-605
- RVA: `0xd7ac7` / VA: `0xeb7ac7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 44 bytes, decoded 44 bytes, 20 instructions
- Body SHA256: `69a085e0c51e1022832089ecd64cf453a4d9176983efbb591d6e38b1ec162556`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd7ac7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd7ac7.txt`

<!-- procedure-contracts: 0xd7ac7 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x205515 (FUN_00fe5515)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, pop:4, push:2, call:2, test:2, je:2, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xdeb37d, 0xeb7af0, 0xfe5515, 0xeb7af0, 0xf7142c

## Supported behavioral claims
A 20-instruction body over 44 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, pop:4, push:2, call:2, test:2, je:2, jmp:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x205515 (FUN_00fe5515). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd7ac7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00eb7ac7 push ebp
00eb7ac8 mov ebp esp
00eb7aca mov ecx dword ptr [ebp + 8]
00eb7acd push esi
00eb7ace call 0xdeb37d
00eb7ad3 mov esi eax
00eb7ad5 test esi esi
00eb7ad7 je 0xeb7af0
00eb7ad9 mov ecx dword ptr [ebp + 0xc]
00eb7adc call 0xfe5515
00eb7ae1 test eax eax
00eb7ae3 je 0xeb7af0
00eb7ae5 mov ecx esi
00eb7ae7 mov edx eax
00eb7ae9 pop esi
00eb7aea pop ebp
00eb7aeb jmp 0xf7142c
00eb7af0 pop esi
00eb7af1 pop ebp
00eb7af2 ret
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
