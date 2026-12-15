# FUN_00e1ced0 (0x3ced0)

- Ticket: T-332
- RVA: `0x3ced0` / VA: `0xe1ced0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 72 bytes, decoded 72 bytes, 23 instructions
- Body SHA256: `5bfa1ac6f57cec2f4ea533e052596269168550c7e911078a333be043aa5e36d8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x3ced0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3ced0.txt`

<!-- procedure-contracts: 0x3ced0 -->

## Observed static contract
- Direct callees observed: 0xb26e (FUN_00deb26e), 0xdd4d (FUN_00dedd4d), 0xb26e (FUN_00deb26e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:4, pop:4, call:3, test:1, je:1, sub:1, and:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe1cefe, 0xdeb26e, 0xdedd4d, 0xdeb26e

## Supported behavioral claims
This body a 23-instruction body over 72 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:4, pop:4, call:3, test:1, je:1, sub:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb26e (FUN_00deb26e), 0xdd4d (FUN_00dedd4d), 0xb26e (FUN_00deb26e). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3ced0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00e1ced0 mov ecx dword ptr [0xb6925ac]
00e1ced6 test ecx ecx
00e1ced8 je 0xe1cefe
00e1ceda mov eax dword ptr [0xb6925b4]
00e1cedf sub eax ecx
00e1cee1 and eax 0xfffffffc
00e1cee4 push eax
00e1cee5 push ecx
00e1cee6 call 0xdeb26e
00e1ceeb xor eax eax
00e1ceed pop ecx
00e1ceee pop ecx
00e1ceef mov dword ptr [0xb6925ac] eax
00e1cef4 mov dword ptr [0xb6925b0] eax
00e1cef9 mov dword ptr [0xb6925b4] eax
00e1cefe mov ecx 0xb6925a4
00e1cf03 call 0xdedd4d
00e1cf08 push 0x10
00e1cf0a push dword ptr [0xb6925a4]
00e1cf10 call 0xdeb26e
00e1cf15 pop ecx
00e1cf16 pop ecx
00e1cf17 ret
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
