# FUN_0108cfea (0x2acfea)

- Ticket: T-531
- RVA: `0x2acfea` / VA: `0x108cfea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 22 instructions
- Body SHA256: `7de70320618a8f1ac0b0c5fdb08b0ac17cbb265e7cf916c02447123574a0a6f4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-531-0x2acfea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2acfea.txt`

<!-- procedure-contracts: 0x2acfea -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x2ad97b (FUN_0108d83f), 0x2ade24 (FUN_0108dca1), 0x2af705 (FUN_0108f666)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:5, cmp:2, pop:2, je:1, ja:1, lea:1, jmp:1, and:1, call:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x108d00c, 0x108d00c, 0x108d027, 0x11cbdb8, 0x1245d90

## Supported behavioral claims
A 22-instruction body over 69 retained bytes with 3 observed direct callers. Mnemonic profile: push:5, mov:5, cmp:2, pop:2, je:1, ja:1, lea:1, jmp:1, and:1, call:1, add:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2ad97b (FUN_0108d83f), 0x2ade24 (FUN_0108dca1), 0x2af705 (FUN_0108f666). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2acfea; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
0108cfea push ebp
0108cfeb mov ebp esp
0108cfed cmp byte ptr [ebp + 0x10] 0
0108cff1 push esi
0108cff2 je 0x108d00c
0108cff4 cmp dword ptr [ebp + 0xc] 0x80
0108cffb ja 0x108d00c
0108cffd mov esi dword ptr [ebp + 8]
0108d000 mov dword ptr [esi + 0x48] 2
0108d007 lea eax [esi + 0x6c]
0108d00a jmp 0x108d027
0108d00c push dword ptr [ebp + 0x18]
0108d00f mov esi dword ptr [ebp + 8]
0108d012 push 0x11cbdb8
0108d017 push dword ptr [ebp + 0xc]
0108d01a and dword ptr [esi + 0x48] 0
0108d01e call dword ptr [0x1245d90]
0108d024 add esp 0xc
0108d027 mov dword ptr [esi + 0x44] eax
0108d02a pop esi
0108d02b pop ebp
0108d02c ret 0x14
```

## Acceptance
The per-RVA result in [acceptance-t531.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t531.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-531` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
