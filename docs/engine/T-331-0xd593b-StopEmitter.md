# StopEmitter (0xd593b)

- Ticket: T-331
- RVA: `0xd593b` / VA: `0xeb593b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 44 bytes, decoded 44 bytes, 16 instructions
- Body SHA256: `253c3b475d4843c7dfd4484b1e169ac3c786e28eb910b69c6db5d98b1a83b575`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xd593b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd593b.txt`

<!-- procedure-contracts: 0xd593b -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x1554b3 (FUN_00f354b3)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:2, call:2, test:1, je:1, dec:1, btr:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf36c88, 0xeb5965, 0xf354b3

## Supported behavioral claims
This body a 16-instruction body over 44 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:2, call:2, test:1, je:1, dec:1, btr:1, pop:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x1554b3 (FUN_00f354b3). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd593b; no runtime behavior is claimed.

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
00eb593b push ebp
00eb593c mov ebp esp
00eb593e mov ecx dword ptr [ebp + 8]
00eb5941 call 0xf36c88
00eb5946 test eax eax
00eb5948 je 0xeb5965
00eb594a mov ecx dword ptr [ebp + 0xc]
00eb594d mov edx dword ptr [eax + 0x4b0]
00eb5953 dec ecx
00eb5954 btr edx ecx
00eb5957 mov ecx eax
00eb5959 push edx
00eb595a mov dword ptr [eax + 0x4b0] edx
00eb5960 call 0xf354b3
00eb5965 pop ebp
00eb5966 ret
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
