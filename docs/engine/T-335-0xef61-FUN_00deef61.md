# FUN_00deef61 (0xef61)

- Ticket: T-335
- RVA: `0xef61` / VA: `0xdeef61`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 67 bytes, decoded 67 bytes, 29 instructions
- Body SHA256: `6921cb0e6c75e897febe0400d0aa8a672d999558fd0117ebb088a1f84c2e6eea`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xef61.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xef61.txt`

<!-- procedure-contracts: 0xef61 -->

## Observed static contract
- Direct callees observed: 0xf0aa (FUN_00def0aa)
- Direct callers observed (2 total): 0xc00be (FUN_00ea0031), 0xc0550 (FUN_00ea0518)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:10, push:8, pop:4, call:2, sub:1, cmp:1, jae:1, inc:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdef0aa, 0xdeef94, 0x1185d8c, 0x1133360

## Supported behavioral claims
This body a 29-instruction body over 67 retained bytes with 2 observed direct callers. Mnemonic profile: mov:10, push:8, pop:4, call:2, sub:1, cmp:1, jae:1, inc:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xf0aa (FUN_00def0aa). Direct callers (sample): 0xc00be (FUN_00ea0031), 0xc0550 (FUN_00ea0518). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xef61; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 29 instructions)
```asm
00deef61 push ebp
00deef62 mov ebp esp
00deef64 push ebx
00deef65 push esi
00deef66 mov esi ecx
00deef68 push edi
00deef69 push dword ptr [ebp + 8]
00deef6c mov edi dword ptr [esi]
00deef6e mov ebx dword ptr [edi + 4]
00deef71 push ebx
00deef72 push edi
00deef73 call 0xdef0aa
00deef78 mov edx eax
00deef7a mov ecx 0xaaaaaa9
00deef7f mov eax dword ptr [esi + 4]
00deef82 sub ecx eax
00deef84 cmp ecx 1
00deef87 jae 0xdeef94
00deef89 push 0x1185d8c
00deef8e call dword ptr [0x1133360]
00deef94 inc eax
00deef95 mov dword ptr [esi + 4] eax
00deef98 mov dword ptr [edi + 4] edx
00deef9b pop edi
00deef9c pop esi
00deef9d mov dword ptr [ebx] edx
00deef9f pop ebx
00deefa0 pop ebp
00deefa1 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
