# GetTeamplayRanges (0xd99bd)

- Ticket: T-605
- RVA: `0xd99bd` / VA: `0xeb99bd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 57 bytes, decoded 57 bytes, 20 instructions
- Body SHA256: `120076961d72531b56861dbf4571653642f24621e29167fd213c4640d398193e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd99bd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd99bd.txt`

<!-- procedure-contracts: 0xd99bd -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:11, push:1, xor:1, test:1, cmovs:1, inc:1, cmp:1, cmovg:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x117a060, 0x117a058, 0x117a050

## Supported behavioral claims
A 20-instruction body over 57 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, push:1, xor:1, test:1, cmovs:1, inc:1, cmp:1, cmovg:1, pop:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd99bd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00eb99bd push ebp
00eb99be mov ebp esp
00eb99c0 mov edx dword ptr [ebp + 8]
00eb99c3 xor eax eax
00eb99c5 test edx edx
00eb99c7 cmovs edx eax
00eb99ca inc eax
00eb99cb cmp edx eax
00eb99cd cmovg edx eax
00eb99d0 mov eax dword ptr [ebp + 0xc]
00eb99d3 mov ecx dword ptr [edx*4 + 0x117a060]
00eb99da mov dword ptr [eax] ecx
00eb99dc mov eax dword ptr [ebp + 0x10]
00eb99df mov ecx dword ptr [edx*4 + 0x117a058]
00eb99e6 mov dword ptr [eax] ecx
00eb99e8 mov eax dword ptr [ebp + 0x14]
00eb99eb mov ecx dword ptr [edx*4 + 0x117a050]
00eb99f2 mov dword ptr [eax] ecx
00eb99f4 pop ebp
00eb99f5 ret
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
