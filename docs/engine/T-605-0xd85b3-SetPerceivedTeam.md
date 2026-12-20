# SetPerceivedTeam (0xd85b3)

- Ticket: T-605
- RVA: `0xd85b3` / VA: `0xeb85b3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 41 bytes, decoded 41 bytes, 13 instructions
- Body SHA256: `96624233781575385159066eb3a3a25d89aaf27cd6257d6d9c25962606ea51ff`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd85b3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd85b3.txt`

<!-- procedure-contracts: 0xd85b3 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:3, xor:2, push:1, call:1, test:1, je:1, shl:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xdeb37d, 0xeb85da

## Supported behavioral claims
A 13-instruction body over 41 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, xor:2, push:1, call:1, test:1, je:1, shl:1, and:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd85b3; no runtime behavior is claimed.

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
00eb85b3 push ebp
00eb85b4 mov ebp esp
00eb85b6 mov ecx dword ptr [ebp + 8]
00eb85b9 call 0xdeb37d
00eb85be test eax eax
00eb85c0 je 0xeb85da
00eb85c2 mov ecx dword ptr [ebp + 0xc]
00eb85c5 shl ecx 0xa
00eb85c8 xor ecx dword ptr [eax + 0x46c]
00eb85ce and ecx 0x3c00
00eb85d4 xor dword ptr [eax + 0x46c] ecx
00eb85da pop ebp
00eb85db ret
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
