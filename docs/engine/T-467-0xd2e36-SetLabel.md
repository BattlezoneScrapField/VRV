# SetLabel (0xd2e36)

- Ticket: T-467
- RVA: `0xd2e36` / VA: `0xeb2e36`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 15 instructions
- Body SHA256: `0fa7f02dc5e2e6d9296c2baf357f747b658dd7c4b4b41fdc339db853cdaaca1c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-467-0xd2e36.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2e36.txt`

<!-- procedure-contracts: 0xd2e36 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x155596 (FUN_00f35596)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:3, je:3, push:2, test:2, call:2, cmp:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xeb2e59, 0xeb2e59, 0xf36c88, 0xeb2e59, 0xf35596

## Supported behavioral claims
This body a 15-instruction body over 37 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, je:3, push:2, test:2, call:2, cmp:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x155596 (FUN_00f35596). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2e36; no runtime behavior is claimed.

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
00eb2e36 push ebp
00eb2e37 mov ebp esp
00eb2e39 mov ecx dword ptr [ebp + 8]
00eb2e3c test ecx ecx
00eb2e3e je 0xeb2e59
00eb2e40 cmp dword ptr [ebp + 0xc] 0
00eb2e44 je 0xeb2e59
00eb2e46 call 0xf36c88
00eb2e4b test eax eax
00eb2e4d je 0xeb2e59
00eb2e4f push dword ptr [ebp + 0xc]
00eb2e52 mov ecx eax
00eb2e54 call 0xf35596
00eb2e59 pop ebp
00eb2e5a ret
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
