# SetWeaponMask (0xd7af3)

- Ticket: T-333
- RVA: `0xd7af3` / VA: `0xeb7af3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 30 bytes, decoded 30 bytes, 12 instructions
- Body SHA256: `5e4d6c298227aee7ac1621569803396e8e28acc17494ef59927cbe640b699e67`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd7af3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd7af3.txt`

<!-- procedure-contracts: 0xd7af3 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:2, call:2, test:1, je:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xdeb37d, 0xeb7b0f

## Supported behavioral claims
This body a 12-instruction body over 30 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:2, call:2, test:1, je:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd7af3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00eb7af3 push ebp
00eb7af4 mov ebp esp
00eb7af6 mov ecx dword ptr [ebp + 8]
00eb7af9 call 0xdeb37d
00eb7afe test eax eax
00eb7b00 je 0xeb7b0f
00eb7b02 mov edx dword ptr [eax]
00eb7b04 mov ecx eax
00eb7b06 push dword ptr [ebp + 0xc]
00eb7b09 call dword ptr [edx + 0x170]
00eb7b0f pop ebp
00eb7b10 ret
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
