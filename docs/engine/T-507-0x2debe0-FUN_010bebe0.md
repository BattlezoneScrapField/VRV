# FUN_010bebe0 (0x2debe0)

- Ticket: T-507
- RVA: `0x2debe0` / VA: `0x10bebe0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 127 bytes, decoded 127 bytes, 29 instructions
- Body SHA256: `4e210d5a6117e818205aa6a0f36328202ec7d81086ea35b635bff6f6405dabff`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-507-0x2debe0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2debe0.txt`

<!-- procedure-contracts: 0x2debe0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (8 total): 0x119d55 (FUN_00ef9cf5), 0x11b65c (FUN_00efb57d), 0x11bd42 (FUN_00efbd0f), 0x16c5dc (FUN_00f4c52b), 0x1b9f6b (FUN_00f99e70), 0x1eff84 (FUN_00fcfda3), 0x1f0d76 (FUN_00fd0d4b), 0x1f835f (FUN_00fd825a)
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:16, movss:6, ucomiss:1, lahf:1, test:1, jp:1, jmp:1, divss:1, ret:1
- SSE/FPU mnemonics: divss, movss, ucomiss
- Stack memory operands: 0
- Image immediates referenced: 0x11fd04c, 0x10bebfb, 0x11fd7b0, 0x10bec07, 0x11fd27c, 0x123d730, 0x123d734, 0x123d740

## Supported behavioral claims
A 29-instruction body over 127 retained bytes with 8 observed direct callers. Mnemonic profile: mov:16, movss:6, ucomiss:1, lahf:1, test:1, jp:1, jmp:1, divss:1, ret:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x119d55 (FUN_00ef9cf5), 0x11b65c (FUN_00efb57d), 0x11bd42 (FUN_00efbd0f), 0x16c5dc (FUN_00f4c52b), 0x1b9f6b (FUN_00f99e70), 0x1eff84 (FUN_00fcfda3). SSE/FPU mnemonics: divss, movss, ucomiss. These are static observations from the retained linear decode of 0x2debe0; no runtime behavior is claimed.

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
010bebe0 ucomiss xmm1 dword ptr [0x11fd04c]
010bebe7 movss dword ptr [ecx] xmm1
010bebeb lahf
010bebec test ah 0x44
010bebef jp 0x10bebfb
010bebf1 movss xmm0 dword ptr [0x11fd7b0]
010bebf9 jmp 0x10bec07
010bebfb movss xmm0 dword ptr [0x11fd27c]
010bec03 divss xmm0 xmm1
010bec07 movss dword ptr [ecx + 4] xmm0
010bec0c movss xmm0 dword ptr [0x126c8dc]
010bec14 movss dword ptr [ecx + 8] xmm0
010bec19 mov eax dword ptr [0x12a8e18]
010bec1e mov eax dword ptr [eax + 0x60]
010bec21 mov dword ptr [ecx + 0xc] eax
010bec24 mov eax dword ptr [0x12a8e18]
010bec29 mov eax dword ptr [eax + 0x64]
010bec2c mov dword ptr [ecx + 0x10] eax
010bec2f mov eax dword ptr [0x123d730]
010bec34 mov dword ptr [ecx + 0x14] eax
010bec37 mov eax dword ptr [0x123d734]
010bec3c mov dword ptr [ecx + 0x18] eax
010bec3f mov eax dword ptr [0x123d740]
010bec44 mov dword ptr [ecx + 0x1c] eax
010bec47 mov eax ecx
010bec49 mov dword ptr [ecx + 0x20] 0x1010000
010bec50 mov dword ptr [ecx + 0x24] 0
010bec57 mov dword ptr [ecx + 0x28] 0
010bec5e ret
```

## Acceptance
The per-RVA result in [acceptance-t507.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t507.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-507` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
