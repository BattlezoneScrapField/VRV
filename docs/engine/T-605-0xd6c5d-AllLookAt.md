# AllLookAt (0xd6c5d)

- Ticket: T-605
- RVA: `0xd6c5d` / VA: `0xeb6c5d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 70 bytes, decoded 70 bytes, 26 instructions
- Body SHA256: `110e4afb09b0f466ef44f82bd99bcbb35d42b03c9f4cf36e304ced3655adda5d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6c5d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6c5d.txt`

<!-- procedure-contracts: 0xd6c5d -->

## Observed static contract
- Direct callees observed: 0xd6ca3 (LookAt)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:6, pop:3, and:2, cmp:2, jne:2, jmp:1, call:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xeb6c95, 0xeb6c92, 0xeb6ca3, 0xeb6c70

## Supported behavioral claims
A 26-instruction body over 70 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, push:6, pop:3, and:2, cmp:2, jne:2, jmp:1, call:1, add:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xd6ca3 (LookAt). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6c5d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00eb6c5d push ebp
00eb6c5e mov ebp esp
00eb6c60 and esp 0xfffffff8
00eb6c63 push esi
00eb6c64 push edi
00eb6c65 mov edi dword ptr [0x126d838]
00eb6c6b mov esi dword ptr [edi + 4]
00eb6c6e jmp 0xeb6c95
00eb6c70 mov eax dword ptr [ecx + 0x2e8]
00eb6c76 and eax 0xf
00eb6c79 cmp eax dword ptr [ebp + 8]
00eb6c7c jne 0xeb6c92
00eb6c7e push dword ptr [ebp + 0x10]
00eb6c81 push dword ptr [ebp + 0xc]
00eb6c84 push dword ptr [ecx + 0x2e0]
00eb6c8a call 0xeb6ca3
00eb6c8f add esp 0xc
00eb6c92 mov esi dword ptr [esi + 4]
00eb6c95 mov ecx dword ptr [esi + 0xc]
00eb6c98 cmp ecx dword ptr [edi + 0xc]
00eb6c9b jne 0xeb6c70
00eb6c9d pop edi
00eb6c9e pop esi
00eb6c9f mov esp ebp
00eb6ca1 pop ebp
00eb6ca2 ret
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
