# GetLabel (0xd2e5b)

- Ticket: T-604
- RVA: `0xd2e5b` / VA: `0xeb2e5b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 57 bytes, decoded 57 bytes, 23 instructions
- Body SHA256: `8738a5eef79e80941b3227ddbd3ac0718d9dfc0c2e8ad421e77304e7335bd14a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd2e5b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2e5b.txt`

<!-- procedure-contracts: 0xd2e5b -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: push:6, mov:4, pop:3, test:2, je:2, call:2, ret:2, add:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb2e90, 0xf36c88, 0xeb2e90, 0x1133958

## Supported behavioral claims
A 23-instruction body over 57 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, mov:4, pop:3, test:2, je:2, call:2, ret:2, add:1, xor:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2e5b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00eb2e5b push ebp
00eb2e5c mov ebp esp
00eb2e5e mov ecx dword ptr [ebp + 8]
00eb2e61 test ecx ecx
00eb2e63 je 0xeb2e90
00eb2e65 call 0xf36c88
00eb2e6a test eax eax
00eb2e6c je 0xeb2e90
00eb2e6e push esi
00eb2e6f push -1
00eb2e71 push dword ptr [eax + 0x480]
00eb2e77 mov esi 0xb6d9118
00eb2e7c push 0x400
00eb2e81 push esi
00eb2e82 call dword ptr [0x1133958]
00eb2e88 add esp 0x10
00eb2e8b mov eax esi
00eb2e8d pop esi
00eb2e8e pop ebp
00eb2e8f ret
00eb2e90 xor eax eax
00eb2e92 pop ebp
00eb2e93 ret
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
