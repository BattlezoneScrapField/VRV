# GetSpawnpoint (0xd5fe2)

- Ticket: T-605
- RVA: `0xd5fe2` / VA: `0xeb5fe2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 19 bytes, decoded 19 bytes, 8 instructions
- Body SHA256: `de10fd0cbaa314898c60e8536152ee7f6e29b3a60e217f058dca1211bc5afc27`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5fe2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5fe2.txt`

<!-- procedure-contracts: 0xd5fe2 -->

## Observed static contract
- Direct callees observed: 0x180937 (FUN_00f60937)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xf60937

## Supported behavioral claims
A 8-instruction body over 19 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:1, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x180937 (FUN_00f60937). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5fe2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 8 instructions)
```asm
00eb5fe2 push ebp
00eb5fe3 mov ebp esp
00eb5fe5 mov edx dword ptr [ebp + 0xc]
00eb5fe8 mov ecx dword ptr [ebp + 8]
00eb5feb call 0xf60937
00eb5ff0 mov eax dword ptr [ebp + 8]
00eb5ff3 pop ebp
00eb5ff4 ret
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
