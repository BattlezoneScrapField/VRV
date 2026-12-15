# GetNetworkListItem (0xd2c5d)

- Ticket: T-469
- RVA: `0xd2c5d` / VA: `0xeb2c5d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 49 bytes, decoded 49 bytes, 21 instructions
- Body SHA256: `30dc0d5ad032c206dc74ff62666c68e343e4bd831cdcb1cc4936c12b17e88d29`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-469-0xd2c5d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2c5d.txt`

<!-- procedure-contracts: 0xd2c5d -->

## Observed static contract
- Direct callees observed: 0x1d6283 (FUN_00fb6283)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: push:6, mov:5, pop:3, call:2, ret:2, test:1, jne:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfb6283, 0xeb2c71, 0x1133958

## Supported behavioral claims
A 21-instruction body over 49 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, mov:5, pop:3, call:2, ret:2, test:1, jne:1, add:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x1d6283 (FUN_00fb6283). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2c5d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00eb2c5d push ebp
00eb2c5e mov ebp esp
00eb2c60 mov edx dword ptr [ebp + 0xc]
00eb2c63 mov ecx dword ptr [ebp + 8]
00eb2c66 call 0xfb6283
00eb2c6b test eax eax
00eb2c6d jne 0xeb2c71
00eb2c6f pop ebp
00eb2c70 ret
00eb2c71 push esi
00eb2c72 push -1
00eb2c74 push eax
00eb2c75 push 0x400
00eb2c7a mov esi 0xb6d9518
00eb2c7f push esi
00eb2c80 call dword ptr [0x1133958]
00eb2c86 add esp 0x10
00eb2c89 mov eax esi
00eb2c8b pop esi
00eb2c8c pop ebp
00eb2c8d ret
```

## Acceptance
The per-RVA result in [acceptance-t469.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t469.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-469` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
