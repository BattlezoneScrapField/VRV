# Read (0xd60bc)

- Ticket: T-479
- RVA: `0xd60bc` / VA: `0xeb60bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 15 instructions
- Body SHA256: `6adcf809f7b9cb50db698911f5199432193124df352ca4f4b8347f0253128a62`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-479-0xd60bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd60bc.txt`

<!-- procedure-contracts: 0xd60bc -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, test:1, je:1, shl:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb60e0, 0x1185e00

## Supported behavioral claims
A 15-instruction body over 40 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, test:1, je:1, shl:1, call:1, pop:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd60bc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00eb60bc push ebp
00eb60bd mov ebp esp
00eb60bf mov ecx dword ptr [0x12a2e34]
00eb60c5 test ecx ecx
00eb60c7 je 0xeb60e0
00eb60c9 mov eax dword ptr [ebp + 0xc]
00eb60cc mov edx dword ptr [ecx]
00eb60ce push 0x1185e00
00eb60d3 shl eax 2
00eb60d6 push eax
00eb60d7 push dword ptr [ebp + 8]
00eb60da call dword ptr [edx + 0x88]
00eb60e0 mov al 1
00eb60e2 pop ebp
00eb60e3 ret
```

## Acceptance
The per-RVA result in [acceptance-t479.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t479.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-479` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
