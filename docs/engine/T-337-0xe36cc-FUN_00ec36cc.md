# FUN_00ec36cc (0xe36cc)

- Ticket: T-337
- RVA: `0xe36cc` / VA: `0xec36cc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 87 bytes, decoded 87 bytes, 25 instructions
- Body SHA256: `aa19271a4eea15020e4f45af91938dba6f40c79e468c3dbef60f2cfa9e22d412`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xe36cc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe36cc.txt`

<!-- procedure-contracts: 0xe36cc -->

## Observed static contract
- Direct callees observed: 0xe6bc0 (FUN_00ec6bc0)
- Direct callers observed (1 total): 0xe5996 (FUN_00ec595c)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:6, pop:2, addss:2, call:1, movss:1, cvttss2si:1, add:1, leave:1, ret:1
- SSE/FPU mnemonics: addss, cvttss2si, movss
- Stack memory operands: 2
- Image immediates referenced: 0xec6bc0, 0x118f66c, 0x11fd1d4

## Supported behavioral claims
This body a 25-instruction body over 87 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:6, pop:2, addss:2, call:1, movss:1, cvttss2si:1, add:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe6bc0 (FUN_00ec6bc0). Direct callers (sample): 0xe5996 (FUN_00ec595c). SSE/FPU mnemonics: addss, cvttss2si, movss. These are static observations from the retained linear decode of 0xe36cc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00ec36cc push ebp
00ec36cd mov ebp esp
00ec36cf push ecx
00ec36d0 push esi
00ec36d1 push 0
00ec36d3 push dword ptr [ebp + 8]
00ec36d6 mov esi ecx
00ec36d8 mov dword ptr [ebp - 4] esi
00ec36db call 0xec6bc0
00ec36e0 push 6
00ec36e2 pop eax
00ec36e3 mov dword ptr [esi + 0x11c] eax
00ec36e9 mov dword ptr [esi + 0x12c] eax
00ec36ef mov dword ptr [esi] 0x118f66c
00ec36f5 mov ecx dword ptr [0x12a8e18]
00ec36fb movss xmm0 dword ptr [ecx + 0xc8]
00ec3703 addss xmm0 xmm0
00ec3707 addss xmm0 dword ptr [0x11fd1d4]
00ec370f cvttss2si eax xmm0
00ec3713 add eax dword ptr [ecx + 0x60]
00ec3716 mov dword ptr [esi + 0xd4] eax
00ec371c mov eax esi
00ec371e pop esi
00ec371f leave
00ec3720 ret 4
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
