# FUN_00f48fbb (0x168fbb)

- Ticket: T-436
- RVA: `0x168fbb` / VA: `0xf48fbb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 114 bytes, decoded 114 bytes, 32 instructions
- Body SHA256: `978d1db6122dfa52b975b13c6ed8a98c7866cce8ee1901cc2c271e41c34d14c4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-436-0x168fbb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x168fbb.txt`

<!-- procedure-contracts: 0x168fbb -->

## Observed static contract
- Direct callees observed: 0x1326f4 (FUN_00f126f4), 0x7458d (memset)
- Direct callers observed (1 total): 0x4285 (unnamed)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:14, mov:9, call:3, pop:2, xor:1, add:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11a1dfc, 0xf126f4, 0x11a1e18, 0xe5458d, 0x11a1e08, 0x1133958

## Supported behavioral claims
This body a 32-instruction body over 114 retained bytes with 1 observed direct callers. Mnemonic profile: push:14, mov:9, call:3, pop:2, xor:1, add:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x1326f4 (FUN_00f126f4), 0x7458d (memset). Direct callers (sample): 0x4285 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x168fbb; no runtime behavior is claimed.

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
00f48fbb push ebp
00f48fbc mov ebp esp
00f48fbe push ecx
00f48fbf push ebx
00f48fc0 push esi
00f48fc1 push 9
00f48fc3 push 0x11a1dfc
00f48fc8 mov esi 0x1597e70
00f48fcd push 0x4f424a53
00f48fd2 mov ecx esi
00f48fd4 call 0xf126f4
00f48fd9 push 0x4c
00f48fdb xor ebx ebx
00f48fdd mov dword ptr [0x1597e70] 0x11a1e18
00f48fe7 push ebx
00f48fe8 push 0x159a5c0
00f48fed call 0xe5458d
00f48ff2 push -1
00f48ff4 push 0x11a1e08
00f48ff9 push 0x40
00f48ffb push 0x159a5c8
00f49000 mov dword ptr [0x1599548] ebx
00f49006 mov byte ptr [0x159954d] bl
00f4900c mov dword ptr [0x159a60c] ebx
00f49012 mov dword ptr [0x159a5c0] 0x41f00000
00f4901c call dword ptr [0x1133958]
00f49022 add esp 0x1c
00f49025 mov eax esi
00f49027 pop esi
00f49028 pop ebx
00f49029 leave
00f4902a ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t436.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t436.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-436` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
