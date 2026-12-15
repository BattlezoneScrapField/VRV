# Network_SetInteger (0xd46b4)

- Ticket: T-337
- RVA: `0xd46b4` / VA: `0xeb46b4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 89 bytes, decoded 89 bytes, 33 instructions
- Body SHA256: `b4fee1becaa5c666fe7314560fdbe64b7234e617e247a6951441be6e66254079`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xd46b4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd46b4.txt`

<!-- procedure-contracts: 0xd46b4 -->

## Observed static contract
- Direct callees observed: 0x3335b6 (FUN_011135b6), 0x334225 (FUN_01114225), 0x32dd81 (FUN_0110dd81), 0x1d86ab (FUN_00fb86ab)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "jumps_conditional": 4, "returns": 2}`
- Mnemonic profile: push:7, mov:6, call:4, pop:4, cmp:3, je:3, add:2, ret:2, test:1, jl:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xeb470b, 0x11135b6, 0xeb470b, 0x1114225, 0x110dd81, 0xeb46f8, 0xeb46e7, 0xfb86ab

## Supported behavioral claims
This body a 33-instruction body over 89 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:6, call:4, pop:4, cmp:3, je:3, add:2, ret:2. Branch census: {"calls_direct": 4, "jumps_conditional": 4, "returns": 2}. Resolved callees (sample): 0x3335b6 (FUN_011135b6), 0x334225 (FUN_01114225), 0x32dd81 (FUN_0110dd81), 0x1d86ab (FUN_00fb86ab). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd46b4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 33 instructions)
```asm
00eb46b4 push ebp
00eb46b5 mov ebp esp
00eb46b7 cmp byte ptr [0x129aa0d] 0
00eb46be je 0xeb470b
00eb46c0 mov ecx dword ptr [ebp + 8]
00eb46c3 call 0x11135b6
00eb46c8 test eax eax
00eb46ca je 0xeb470b
00eb46cc push dword ptr [ebp + 0xc]
00eb46cf mov ecx eax
00eb46d1 call 0x1114225
00eb46d6 push 0
00eb46d8 push dword ptr [ebp + 8]
00eb46db call 0x110dd81
00eb46e0 pop ecx
00eb46e1 pop ecx
00eb46e2 mov ecx 0x129b910
00eb46e7 cmp eax dword ptr [ecx]
00eb46e9 je 0xeb46f8
00eb46eb add ecx 4
00eb46ee cmp ecx 0x129bf10
00eb46f4 jl 0xeb46e7
00eb46f6 pop ebp
00eb46f7 ret
00eb46f8 mov edx dword ptr [ebp + 0xc]
00eb46fb mov ecx eax
00eb46fd push 1
00eb46ff push 1
00eb4701 push 1
00eb4703 call 0xfb86ab
00eb4708 add esp 0xc
00eb470b pop ebp
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
