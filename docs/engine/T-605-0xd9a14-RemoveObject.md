# RemoveObject (0xd9a14)

- Ticket: T-605
- RVA: `0xd9a14` / VA: `0xeb9a14`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 18 instructions
- Body SHA256: `edfd0c3995f781e079e765a90fb348ba56ee0565f3e2907f71886821e00d05ec`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd9a14.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd9a14.txt`

<!-- procedure-contracts: 0xd9a14 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 1, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:4, pop:3, test:2, je:2, jmp:2, push:1, cmp:1, jne:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb9a2c, 0xeb9a2c, 0xe7fc85, 0xdeb37d, 0xeb9a40

## Supported behavioral claims
A 18-instruction body over 46 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, pop:3, test:2, je:2, jmp:2, push:1, cmp:1, jne:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 1, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd9a14; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00eb9a14 push ebp
00eb9a15 mov ebp esp
00eb9a17 mov ecx dword ptr [ebp + 8]
00eb9a1a test ecx ecx
00eb9a1c je 0xeb9a2c
00eb9a1e cmp ecx dword ptr [0x1263dcc]
00eb9a24 jne 0xeb9a2c
00eb9a26 pop ebp
00eb9a27 jmp 0xe7fc85
00eb9a2c call 0xdeb37d
00eb9a31 test eax eax
00eb9a33 je 0xeb9a40
00eb9a35 mov edx dword ptr [eax]
00eb9a37 mov ecx eax
00eb9a39 pop ebp
00eb9a3a jmp dword ptr [edx + 0x8c]
00eb9a40 pop ebp
00eb9a41 ret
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
