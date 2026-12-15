# FUN_00debab3 (0xbab3)

- Ticket: T-335
- RVA: `0xbab3` / VA: `0xdebab3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 70 bytes, decoded 70 bytes, 29 instructions
- Body SHA256: `76530d4764b10ac748e393fbb50703cb3a279fd20e7005f2892b35a0eb85272c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xbab3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbab3.txt`

<!-- procedure-contracts: 0xbab3 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (45 total): 0xbbe8 (FUN_00debb3d), 0xbc16 (FUN_00debb3d), 0xd594 (FUN_00ded3d5), 0xd5cb (FUN_00ded3d5), 0xd64c (FUN_00ded3d5), 0xd868 (FUN_00ded79e), 0xd898 (FUN_00ded79e), 0x16d80 (FUN_00df6cb7)
- Branch census: `{"jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:16, cmp:3, jne:3, push:2, jmp:2, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdebacd, 0xdebadf, 0xdebaee, 0xdebaec, 0xdebaee

## Supported behavioral claims
This body a 29-instruction body over 70 retained bytes with 45 observed direct callers. Mnemonic profile: mov:16, cmp:3, jne:3, push:2, jmp:2, pop:2, ret:1. Branch census: {"jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xbbe8 (FUN_00debb3d), 0xbc16 (FUN_00debb3d), 0xd594 (FUN_00ded3d5), 0xd5cb (FUN_00ded3d5), 0xd64c (FUN_00ded3d5), 0xd868 (FUN_00ded79e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbab3; no runtime behavior is claimed.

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
00debab3 push ebp
00debab4 mov ebp esp
00debab6 mov edx dword ptr [ebp + 8]
00debab9 push esi
00debaba mov esi dword ptr [edx]
00debabc mov eax dword ptr [esi + 8]
00debabf mov dword ptr [edx] eax
00debac1 mov eax dword ptr [esi + 8]
00debac4 cmp byte ptr [eax + 0xd] 0
00debac8 jne 0xdebacd
00debaca mov dword ptr [eax + 4] edx
00debacd mov eax dword ptr [edx + 4]
00debad0 mov dword ptr [esi + 4] eax
00debad3 mov eax dword ptr [ecx]
00debad5 cmp edx dword ptr [eax + 4]
00debad8 jne 0xdebadf
00debada mov dword ptr [eax + 4] esi
00debadd jmp 0xdebaee
00debadf mov eax dword ptr [edx + 4]
00debae2 cmp edx dword ptr [eax + 8]
00debae5 jne 0xdebaec
00debae7 mov dword ptr [eax + 8] esi
00debaea jmp 0xdebaee
00debaec mov dword ptr [eax] esi
00debaee mov dword ptr [esi + 8] edx
00debaf1 mov dword ptr [edx + 4] esi
00debaf4 pop esi
00debaf5 pop ebp
00debaf6 ret 4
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
