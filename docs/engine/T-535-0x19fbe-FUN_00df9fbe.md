# FUN_00df9fbe (0x19fbe)

- Ticket: T-535
- RVA: `0x19fbe` / VA: `0xdf9fbe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 13 instructions
- Body SHA256: `7efb2f6acc3db9858756c775c1dd59ed1d40673aac0996757aa88df843770e77`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-535-0x19fbe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19fbe.txt`

<!-- procedure-contracts: 0x19fbe -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (5 total): 0x155eb4 (FUN_00f35e90), 0x23889b (FUN_0101888b), 0x23bf6a (FUN_0101bafc), 0x23d93d (FUN_0101d83c), 0x2423ea (FUN_010223da)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:6, and:4, push:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: none

## Supported behavioral claims
A 13-instruction body over 43 retained bytes with 5 observed direct callers. Mnemonic profile: mov:6, and:4, push:1, pop:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x155eb4 (FUN_00f35e90), 0x23889b (FUN_0101888b), 0x23bf6a (FUN_0101bafc), 0x23d93d (FUN_0101d83c), 0x2423ea (FUN_010223da). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x19fbe; no runtime behavior is claimed.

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
00df9fbe push ebp
00df9fbf mov ebp esp
00df9fc1 mov edx dword ptr [ebp + 8]
00df9fc4 mov eax dword ptr [ecx + 0x2e4]
00df9fca mov dword ptr [edx] eax
00df9fcc mov eax dword ptr [ecx + 0x2e0]
00df9fd2 and dword ptr [edx + 8] 0
00df9fd6 and dword ptr [edx + 0xc] 0
00df9fda and dword ptr [edx + 0x10] 0
00df9fde and dword ptr [edx + 0x14] 0
00df9fe2 mov dword ptr [edx + 4] eax
00df9fe5 pop ebp
00df9fe6 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t535.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t535.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-535` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
