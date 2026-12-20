# FUN_00f96fdf (0x1b6fdf)

- Ticket: T-606
- RVA: `0x1b6fdf` / VA: `0xf96fdf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 124 bytes, decoded 124 bytes, 32 instructions
- Body SHA256: `fe890426cacf2668fb8e392de13639e2d48a324a8ca3a5ff03327803d36f6739`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1b6fdf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1b6fdf.txt`

<!-- procedure-contracts: 0x1b6fdf -->

## Observed static contract
- Direct callees observed: 0x1c5a8 (FUN_00dfc5a8)
- Direct callers observed (10 total): 0x1b33af (FUN_00f9328f), 0x1b5948 (FUN_00f958e4), 0x1b5d0f (FUN_00f95ac4), 0x1b5fea (FUN_00f95ac4), 0x1b6204 (FUN_00f95ac4), 0x1b6495 (FUN_00f95ac4), 0x1b66ff (FUN_00f95ac4), 0x1b69c7 (FUN_00f95ac4)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: movups:15, mov:3, test:2, jne:2, jmp:2, push:1, and:1, call:1, movss:1, comiss:1, jae:1, pop:1
- SSE/FPU mnemonics: comiss, movss
- Stack memory operands: 1
- Image immediates referenced: 0xf96ff3, 0xdfc5a8, 0xf97055, 0xf9702a, 0x11fd684, 0xf9702a, 0xf97051

## Supported behavioral claims
A 32-instruction body over 124 retained bytes with 10 observed direct callers. Mnemonic profile: movups:15, mov:3, test:2, jne:2, jmp:2, push:1, and:1, call:1, movss:1, comiss:1, jae:1, pop:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1c5a8 (FUN_00dfc5a8). Direct callers (sample): 0x1b33af (FUN_00f9328f), 0x1b5948 (FUN_00f958e4), 0x1b5d0f (FUN_00f95ac4), 0x1b5fea (FUN_00f95ac4), 0x1b6204 (FUN_00f95ac4), 0x1b6495 (FUN_00f95ac4). SSE/FPU mnemonics: comiss, movss. These are static observations from the retained linear decode of 0x1b6fdf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00f96fdf push ebp
00f96fe0 mov ebp esp
00f96fe2 and esp 0xfffffff8
00f96fe5 mov eax dword ptr [ebp + 8]
00f96fe8 test eax eax
00f96fea jne 0xf96ff3
00f96fec call 0xdfc5a8
00f96ff1 jmp 0xf97055
00f96ff3 test byte ptr [eax + 0x2e8] 0x80
00f96ffa jne 0xf9702a
00f96ffc movss xmm0 dword ptr [0x11fd684]
00f97004 comiss xmm0 dword ptr [ecx + 0x58]
00f97008 jae 0xf9702a
00f9700a movups xmm0 xmmword ptr [eax + 0x50]
00f9700e movups xmmword ptr [ecx] xmm0
00f97011 movups xmm0 xmmword ptr [eax + 0x60]
00f97015 movups xmmword ptr [ecx + 0x10] xmm0
00f97019 movups xmm0 xmmword ptr [eax + 0x70]
00f9701d movups xmmword ptr [ecx + 0x20] xmm0
00f97021 movups xmm0 xmmword ptr [eax + 0x80]
00f97028 jmp 0xf97051
00f9702a movups xmm0 xmmword ptr [eax + 0x90]
00f97031 movups xmmword ptr [ecx] xmm0
00f97034 movups xmm0 xmmword ptr [eax + 0xa0]
00f9703b movups xmmword ptr [ecx + 0x10] xmm0
00f9703f movups xmm0 xmmword ptr [eax + 0xb0]
00f97046 movups xmmword ptr [ecx + 0x20] xmm0
00f9704a movups xmm0 xmmword ptr [eax + 0xc0]
00f97051 movups xmmword ptr [ecx + 0x30] xmm0
00f97055 mov esp ebp
00f97057 pop ebp
00f97058 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
