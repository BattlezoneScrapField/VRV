# FUN_00f2aaf9 (0x14aaf9)

- Ticket: T-516
- RVA: `0x14aaf9` / VA: `0xf2aaf9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 74 bytes, decoded 74 bytes, 26 instructions
- Body SHA256: `c21708187db3c365ed273885f3a874fcf332546de18d4944972e58558373fb7b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-516-0x14aaf9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14aaf9.txt`

<!-- procedure-contracts: 0x14aaf9 -->

## Observed static contract
- Direct callees observed: 0xc1e0 (FUN_00dec1e0)
- Direct callers observed (2 total): 0x128350 (FUN_00f081df), 0x161378 (FUN_00f41030)
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:11, lea:3, call:3, add:2, pop:2, xor:1, inc:1, cmp:1, jl:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x119e490, 0xdec1e0, 0x119e49c, 0x113395c, 0x119e4a8, 0x113395c, 0xf2ab03

## Supported behavioral claims
A 26-instruction body over 74 retained bytes with 2 observed direct callers. Mnemonic profile: push:11, lea:3, call:3, add:2, pop:2, xor:1, inc:1, cmp:1, jl:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xc1e0 (FUN_00dec1e0). Direct callers (sample): 0x128350 (FUN_00f081df), 0x161378 (FUN_00f41030). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14aaf9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00f2aaf9 push esi
00f2aafa push edi
00f2aafb xor edi edi
00f2aafd lea esi [ecx + 0x80]
00f2ab03 inc edi
00f2ab04 lea eax [esi - 0x80]
00f2ab07 push edi
00f2ab08 push 0x119e490
00f2ab0d push eax
00f2ab0e call 0xdec1e0
00f2ab13 push 0x119e49c
00f2ab18 lea eax [esi - 0x40]
00f2ab1b push 0x40
00f2ab1d push eax
00f2ab1e call dword ptr [0x113395c]
00f2ab24 push 0x119e4a8
00f2ab29 push 0x40
00f2ab2b push esi
00f2ab2c call dword ptr [0x113395c]
00f2ab32 add esp 0x24
00f2ab35 add esi 0xc4
00f2ab3b cmp edi 0x10
00f2ab3e jl 0xf2ab03
00f2ab40 pop edi
00f2ab41 pop esi
00f2ab42 ret
```

## Acceptance
The per-RVA result in [acceptance-t516.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t516.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-516` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
