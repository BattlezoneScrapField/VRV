# FUN_00def1f0 (0xf1f0)

- Ticket: T-338
- RVA: `0xf1f0` / VA: `0xdef1f0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `c9d5cc8773e5e1ec46d6d40950bc166356987b383bd2af5becdb566a80b4436a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xf1f0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf1f0.txt`

<!-- procedure-contracts: 0xf1f0 -->

## Observed static contract
- Direct callees observed: 0xc1d91 (FUN_00ea1d91), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xea1d91, 0xdef21e, 0xdef214, 0x110c88b, 0xdef21e, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xc1d91 (FUN_00ea1d91), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf1f0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00def1f0 push ebp
00def1f1 mov ebp esp
00def1f3 push esi
00def1f4 mov esi ecx
00def1f6 call 0xea1d91
00def1fb test byte ptr [ebp + 8] 1
00def1ff je 0xdef21e
00def201 test byte ptr [ebp + 8] 4
00def205 jne 0xdef214
00def207 push esi
00def208 mov ecx 0x14ad448
00def20d call 0x110c88b
00def212 jmp 0xdef21e
00def214 push 0x7c
00def216 push esi
00def217 call 0xdeabb0
00def21c pop ecx
00def21d pop ecx
00def21e mov eax esi
00def220 pop esi
00def221 pop ebp
00def222 ret 4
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
