# FUN_0108cbe8 (0x2acbe8)

- Ticket: T-333
- RVA: `0x2acbe8` / VA: `0x108cbe8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 45 bytes, decoded 45 bytes, 17 instructions
- Body SHA256: `377f1c22cbb7cbc3c6e16d3286393461b3e90400915a6f1fd15da5b41968bf61`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x2acbe8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2acbe8.txt`

<!-- procedure-contracts: 0x2acbe8 -->

## Observed static contract
- Direct callees observed: 0x72e5d (FUN_00e52e5d)
- Direct callers observed (2 total): 0x299272 (FUN_01079186), 0x2ab9a9 (FUN_0108b723)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:2, pop:2, inc:1, cmp:1, jne:1, call:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x108cc13, 0xe52e5d

## Supported behavioral claims
This body a 17-instruction body over 45 retained bytes with 2 observed direct callers. Mnemonic profile: mov:7, push:2, pop:2, inc:1, cmp:1, jne:1, call:1, xor:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72e5d (FUN_00e52e5d). Direct callers (sample): 0x299272 (FUN_01079186), 0x2ab9a9 (FUN_0108b723). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2acbe8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
0108cbe8 push ecx
0108cbe9 mov eax dword ptr [0x13dc03c]
0108cbee inc eax
0108cbef mov dword ptr [0x13dc03c] eax
0108cbf4 cmp eax 1
0108cbf7 jne 0x108cc13
0108cbf9 push 0xc
0108cbfb call 0xe52e5d
0108cc00 pop ecx
0108cc01 xor ecx ecx
0108cc03 mov dword ptr [esp] eax
0108cc06 mov dword ptr [0x13dc038] eax
0108cc0b mov dword ptr [eax + 8] ecx
0108cc0e mov dword ptr [eax] ecx
0108cc10 mov dword ptr [eax + 4] ecx
0108cc13 pop ecx
0108cc14 ret
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
