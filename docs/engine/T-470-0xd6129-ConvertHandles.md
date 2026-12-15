# ConvertHandles (0xd6129)

- Ticket: T-470
- RVA: `0xd6129` / VA: `0xeb6129`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 36 bytes, decoded 36 bytes, 18 instructions
- Body SHA256: `cf0b15a7b9443c94c211c0a7b4e09d31d1f1552db6df0de328a42c3d4bdd7876`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-470-0xd6129.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6129.txt`

<!-- procedure-contracts: 0xd6129 -->

## Observed static contract
- Direct callees observed: 0x219bd7 (FUN_00ff9bd7)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:4, push:3, pop:3, cmp:2, xor:1, jle:1, call:1, inc:1, jl:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xeb614a, 0xff9bd7, 0xeb6138

## Supported behavioral claims
A 18-instruction body over 36 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:3, pop:3, cmp:2, xor:1, jle:1, call:1, inc:1, jl:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x219bd7 (FUN_00ff9bd7). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6129; no runtime behavior is claimed.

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
00eb6129 push ebp
00eb612a mov ebp esp
00eb612c push esi
00eb612d xor esi esi
00eb612f cmp dword ptr [ebp + 0xc] esi
00eb6132 jle 0xeb614a
00eb6134 push edi
00eb6135 mov edi dword ptr [ebp + 8]
00eb6138 mov ecx dword ptr [edi + esi*4]
00eb613b call 0xff9bd7
00eb6140 mov dword ptr [edi + esi*4] eax
00eb6143 inc esi
00eb6144 cmp esi dword ptr [ebp + 0xc]
00eb6147 jl 0xeb6138
00eb6149 pop edi
00eb614a pop esi
00eb614b pop ebp
00eb614c ret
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
