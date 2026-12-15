# FUN_00fc95ff (0x1e95ff)

- Ticket: T-293
- RVA: `0x1e95ff` / VA: `0xfc95ff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 228 bytes, decoded 228 bytes, 63 instructions
- Body SHA256: `9792241fc6df2407c8759a940f97a1337cb2e9c4c13bf2051e5f06e4300c2c07`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-293-0x1e95ff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e95ff.txt`

<!-- procedure-contracts: 0x1e95ff -->

## Observed static contract
- Direct callees observed: 0x10844 (FUN_00df0844), 0x1e9420 (FUN_00fc9420)
- Direct callers observed (3 total): 0x1de7c4 (FUN_00fbe763), 0x1e93e4 (FUN_00fc93e1), 0x1eae18 (FUN_00fcae0a)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 12, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: push:31, jmp:13, mov:6, call:3, add:2, pop:2, dec:1, cmp:1, ja:1, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfc96ce, 0xfc96e3, 0xfc96bf, 0xdf0844, 0xfc96ce, 0xfc963d, 0xfc96bf, 0xfc96bf

## Supported behavioral claims
This body a 63-instruction body over 228 retained bytes with 3 observed direct callers. Mnemonic profile: push:31, jmp:13, mov:6, call:3, add:2, pop:2, dec:1, cmp:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 12, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0x10844 (FUN_00df0844), 0x1e9420 (FUN_00fc9420). Direct callers (sample): 0x1de7c4 (FUN_00fbe763), 0x1e93e4 (FUN_00fc93e1), 0x1eae18 (FUN_00fcae0a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e95ff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 63 instructions)
```asm
00fc95ff mov eax dword ptr [0x12a21e4]
00fc9604 push ebx
00fc9605 dec eax
00fc9606 mov byte ptr [0xb6dadf8] 0
00fc960d mov bl cl
00fc960f push esi
00fc9610 mov esi 0xb6dadf8
00fc9615 cmp eax 0xc
00fc9618 ja 0xfc96ce
00fc961e jmp dword ptr [eax*4 + 0xfc96e3]
00fc9625 push -1
00fc9627 push dword ptr [0xb65cdbc]
00fc962d jmp 0xfc96bf
00fc9632 push 0x12a21c0
00fc9637 push dword ptr [0xb65cdc0]
00fc963d push esi
00fc963e call 0xdf0844
00fc9643 add esp 0xc
00fc9646 jmp 0xfc96ce
00fc964b push 0x12a21c0
00fc9650 push dword ptr [0xb65cdc4]
00fc9656 jmp 0xfc963d
00fc9658 push -1
00fc965a push dword ptr [0xb65cdc8]
00fc9660 jmp 0xfc96bf
00fc9662 push -1
00fc9664 push dword ptr [0xb65cdcc]
00fc966a jmp 0xfc96bf
00fc966c push -1
00fc966e push dword ptr [0xb65cdd0]
00fc9674 jmp 0xfc96bf
00fc9676 push -1
```

## Acceptance
The per-RVA result in [acceptance-t293.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t293.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-293` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
