# SetPreGetInCallback (0xd2ae2)

- Ticket: T-602
- RVA: `0xd2ae2` / VA: `0xeb2ae2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 21 bytes, decoded 21 bytes, 9 instructions
- Body SHA256: `000b5932c68a28e020c008474bfcd1face8b06db56a4437bc38352af4ee607e7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd2ae2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2ae2.txt`

<!-- procedure-contracts: 0xd2ae2 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:1, test:1, je:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb2af5

## Supported behavioral claims
A 9-instruction body over 21 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:1, test:1, je:1, pop:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2ae2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00eb2ae2 push ebp
00eb2ae3 mov ebp esp
00eb2ae5 mov ecx dword ptr [0x1263da0]
00eb2aeb test ecx ecx
00eb2aed je 0xeb2af5
00eb2aef mov eax dword ptr [ebp + 8]
00eb2af2 mov dword ptr [ecx + 4] eax
00eb2af5 pop ebp
00eb2af6 ret
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
