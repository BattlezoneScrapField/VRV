# KillPilot (0xd6bc4)

- Ticket: T-605
- RVA: `0xd6bc4` / VA: `0xeb6bc4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 20 instructions
- Body SHA256: `117252f7545f1ab441683639c55d54e73d9307706816d9580e80f994538f4ecf`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6bc4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6bc4.txt`

<!-- procedure-contracts: 0xd6bc4 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x1400f9 (FUN_00f200f9)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:6, push:4, call:3, test:2, je:2, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb6bef, 0xeb6bef, 0xf200f9

## Supported behavioral claims
A 20-instruction body over 46 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:4, call:3, test:2, je:2, pop:2, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x1400f9 (FUN_00f200f9). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6bc4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00eb6bc4 push ebp
00eb6bc5 mov ebp esp
00eb6bc7 mov ecx dword ptr [ebp + 8]
00eb6bca push esi
00eb6bcb call 0xdeb37d
00eb6bd0 mov esi eax
00eb6bd2 test esi esi
00eb6bd4 je 0xeb6bef
00eb6bd6 mov edx dword ptr [esi]
00eb6bd8 mov ecx esi
00eb6bda call dword ptr [edx + 0xcc]
00eb6be0 test al al
00eb6be2 je 0xeb6bef
00eb6be4 push 0
00eb6be6 push 0
00eb6be8 mov ecx esi
00eb6bea call 0xf200f9
00eb6bef pop esi
00eb6bf0 pop ebp
00eb6bf1 ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
