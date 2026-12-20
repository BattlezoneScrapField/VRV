# WhoFollowing (0xd3eb7)

- Ticket: T-604
- RVA: `0xd3eb7` / VA: `0xeb3eb7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 19 instructions
- Body SHA256: `963bafd5c2558336e35c95bb2b6f248fab1806492a0b377da68c0cb0065b8513`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3eb7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3eb7.txt`

<!-- procedure-contracts: 0xd3eb7 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "returns": 3}`
- Mnemonic profile: mov:4, pop:3, ret:3, cmp:2, jne:2, push:1, call:1, test:1, je:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb3ee8, 0xeb3ed7, 0xeb3ee8

## Supported behavioral claims
A 19-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, pop:3, ret:3, cmp:2, jne:2, push:1, call:1, test:1, je:1, xor:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "returns": 3}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd3eb7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00eb3eb7 push ebp
00eb3eb8 mov ebp esp
00eb3eba mov ecx dword ptr [ebp + 8]
00eb3ebd call 0xdeb37d
00eb3ec2 test eax eax
00eb3ec4 je 0xeb3ee8
00eb3ec6 cmp dword ptr [eax + 0x440] 5
00eb3ecd jne 0xeb3ed7
00eb3ecf mov eax dword ptr [eax + 0x444]
00eb3ed5 pop ebp
00eb3ed6 ret
00eb3ed7 cmp dword ptr [eax + 0x458] 5
00eb3ede jne 0xeb3ee8
00eb3ee0 mov eax dword ptr [eax + 0x45c]
00eb3ee6 pop ebp
00eb3ee7 ret
00eb3ee8 xor eax eax
00eb3eea pop ebp
00eb3eeb ret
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
