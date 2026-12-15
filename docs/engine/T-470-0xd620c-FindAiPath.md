# FindAiPath (0xd620c)

- Ticket: T-470
- RVA: `0xd620c` / VA: `0xeb620c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 44 bytes, decoded 44 bytes, 16 instructions
- Body SHA256: `836dfdd565e883a028902773247f6fd93bc894122f540cbb34197f4b25becece`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-470-0xd620c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd620c.txt`

<!-- procedure-contracts: 0xd620c -->

## Observed static contract
- Direct callees observed: 0xa325a (FUN_00e8325a)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: movss:4, mov:3, push:2, xor:2, pop:2, and:1, call:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 3
- Image immediates referenced: 0xe8325a

## Supported behavioral claims
A 16-instruction body over 44 retained bytes with 0 observed direct callers. Mnemonic profile: movss:4, mov:3, push:2, xor:2, pop:2, and:1, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xa325a (FUN_00e8325a). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd620c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00eb620c push ebp
00eb620d mov ebp esp
00eb620f mov eax dword ptr [ebp + 0xc]
00eb6212 xor edx edx
00eb6214 push ecx
00eb6215 and dword ptr [esp] 0
00eb6219 xor ecx ecx
00eb621b movss xmm3 dword ptr [eax + 8]
00eb6220 movss xmm2 dword ptr [eax]
00eb6224 mov eax dword ptr [ebp + 8]
00eb6227 movss xmm1 dword ptr [eax + 8]
00eb622c movss xmm0 dword ptr [eax]
00eb6230 call 0xe8325a
00eb6235 pop ecx
00eb6236 pop ebp
00eb6237 ret
```

## Acceptance
The per-RVA result in [acceptance-t470.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t470.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-470` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
