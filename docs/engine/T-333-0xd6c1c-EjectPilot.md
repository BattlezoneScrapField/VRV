# EjectPilot (0xd6c1c)

- Ticket: T-333
- RVA: `0xd6c1c` / VA: `0xeb6c1c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 42 bytes, decoded 42 bytes, 17 instructions
- Body SHA256: `7e8dba0582a4ecd17a5a532f8c8ff3aeb22b1539a718d70f306505ca83090ce3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd6c1c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6c1c.txt`

<!-- procedure-contracts: 0xd6c1c -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:6, push:2, call:2, test:2, je:2, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb6c43, 0xeb6c43

## Supported behavioral claims
This body a 17-instruction body over 42 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:2, call:2, test:2, je:2, pop:2, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6c1c; no runtime behavior is claimed.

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
00eb6c1c push ebp
00eb6c1d mov ebp esp
00eb6c1f mov ecx dword ptr [ebp + 8]
00eb6c22 push esi
00eb6c23 call 0xdeb37d
00eb6c28 mov esi eax
00eb6c2a test esi esi
00eb6c2c je 0xeb6c43
00eb6c2e mov edx dword ptr [esi]
00eb6c30 mov ecx esi
00eb6c32 call dword ptr [edx + 0xcc]
00eb6c38 test al al
00eb6c3a je 0xeb6c43
00eb6c3c mov byte ptr [esi + 0x722] 1
00eb6c43 pop esi
00eb6c44 pop ebp
00eb6c45 ret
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
