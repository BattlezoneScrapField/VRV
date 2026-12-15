# FUN_00deac84 (0xac84)

- Ticket: T-379
- RVA: `0xac84` / VA: `0xdeac84`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 86 bytes, decoded 86 bytes, 25 instructions
- Body SHA256: `a1706f14b22050e3da18e1577dcd1284ed406c1144ef25418820237f137c2323`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-379-0xac84.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xac84.txt`

<!-- procedure-contracts: 0xac84 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0xa0926 (FUN_00e8079d), 0x1f02ec (FUN_00fd013f), 0x204ade (FUN_00fe4a98), 0x21c47b (FUN_00ffb9ad)
- Branch census: `{"calls_indirect": 2, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: push:7, mov:4, je:4, cmp:3, call:2, add:2, test:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdeac96, 0xdeacd8, 0xdeacb8, 0x1133978, 0xdeacd8, 0x1133978

## Supported behavioral claims
This body a 25-instruction body over 86 retained bytes with 4 observed direct callers. Mnemonic profile: push:7, mov:4, je:4, cmp:3, call:2, add:2, test:1, pop:1, ret:1. Branch census: {"calls_indirect": 2, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xa0926 (FUN_00e8079d), 0x1f02ec (FUN_00fd013f), 0x204ade (FUN_00fe4a98), 0x21c47b (FUN_00ffb9ad). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xac84; no runtime behavior is claimed.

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
00deac84 push ebp
00deac85 mov ebp esp
00deac87 cmp dword ptr [0x126ca28] 0
00deac8e je 0xdeac96
00deac90 cmp byte ptr [ebp + 0xc] 0
00deac94 je 0xdeacd8
00deac96 mov dword ptr [0x126ca28] ecx
00deac9c mov byte ptr [0x126c9e8] 0
00deaca3 test edx edx
00deaca5 je 0xdeacb8
00deaca7 push 0x40
00deaca9 push edx
00deacaa push 0x126c9e8
00deacaf call dword ptr [0x1133978]
00deacb5 add esp 0xc
00deacb8 cmp dword ptr [ebp + 8] 0
00deacbc mov byte ptr [0x126c9a8] 0
00deacc3 je 0xdeacd8
00deacc5 push 0x40
00deacc7 push dword ptr [ebp + 8]
00deacca push 0x126c9a8
00deaccf call dword ptr [0x1133978]
00deacd5 add esp 0xc
00deacd8 pop ebp
00deacd9 ret
```

## Acceptance
The per-RVA result in [acceptance-t379.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t379.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-379` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
