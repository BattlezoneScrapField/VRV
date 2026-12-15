# Write (0xd602d)

- Ticket: T-467
- RVA: `0xd602d` / VA: `0xeb602d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 15 instructions
- Body SHA256: `82f20ee38b831b730e28ff7af9cb51b28fc88ba5dbf4200111df88b6684b5dee`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-467-0xd602d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd602d.txt`

<!-- procedure-contracts: 0xd602d -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, test:1, je:1, shl:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb604e, 0x118d914

## Supported behavioral claims
This body a 15-instruction body over 37 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, test:1, je:1, shl:1, call:1, pop:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd602d; no runtime behavior is claimed.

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
00eb602d push ebp
00eb602e mov ebp esp
00eb6030 mov ecx dword ptr [0x12a2e34]
00eb6036 test ecx ecx
00eb6038 je 0xeb604e
00eb603a mov eax dword ptr [ebp + 0xc]
00eb603d mov edx dword ptr [ecx]
00eb603f push 0x118d914
00eb6044 shl eax 2
00eb6047 push eax
00eb6048 push dword ptr [ebp + 8]
00eb604b call dword ptr [edx + 0x30]
00eb604e mov al 1
00eb6050 pop ebp
00eb6051 ret
```

## Acceptance
The per-RVA result in [acceptance-t467.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t467.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-467` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
