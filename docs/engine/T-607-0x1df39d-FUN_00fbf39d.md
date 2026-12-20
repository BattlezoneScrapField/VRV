# FUN_00fbf39d (0x1df39d)

- Ticket: T-607
- RVA: `0x1df39d` / VA: `0xfbf39d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 41 bytes, decoded 41 bytes, 15 instructions
- Body SHA256: `f11d2f49403d57fcb11db197eec1e96314e25f1ccd4bfaabfc26b3824bd18778`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1df39d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1df39d.txt`

<!-- procedure-contracts: 0x1df39d -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (37 total): 0xd362b (KickPlayer), 0xd5d33 (GetCVarItemInt), 0xd5db0 (GetCVarItemStr), 0x13f685 (FUN_00f1f25a), 0x150988 (FUN_00f3094e), 0x1513aa (FUN_00f30a23), 0x1545db (FUN_00f337c3), 0x1a1b08 (FUN_00f81966)
- Branch census: `{"jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:3, cmp:2, push:1, xor:1, test:1, jle:1, je:1, inc:1, add:1, jl:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfbf3bf, 0xfbf3c4, 0xfbf3b0

## Supported behavioral claims
A 15-instruction body over 41 retained bytes with 37 observed direct callers. Mnemonic profile: mov:3, cmp:2, push:1, xor:1, test:1, jle:1, je:1, inc:1, add:1, jl:1, pop:1, ret:1. Branch census: {"jumps_conditional": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xd362b (KickPlayer), 0xd5d33 (GetCVarItemInt), 0xd5db0 (GetCVarItemStr), 0x13f685 (FUN_00f1f25a), 0x150988 (FUN_00f3094e), 0x1513aa (FUN_00f30a23). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1df39d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00fbf39d push esi
00fbf39e mov esi dword ptr [0x129aa58]
00fbf3a4 xor eax eax
00fbf3a6 test esi esi
00fbf3a8 jle 0xfbf3bf
00fbf3aa mov edx dword ptr [0x129aa54]
00fbf3b0 cmp dword ptr [edx] ecx
00fbf3b2 je 0xfbf3c4
00fbf3b4 inc eax
00fbf3b5 add edx 0xf70
00fbf3bb cmp eax esi
00fbf3bd jl 0xfbf3b0
00fbf3bf mov eax 0xa5a5a5a5
00fbf3c4 pop esi
00fbf3c5 ret
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
