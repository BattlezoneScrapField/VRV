# `scalar_deleting_destructor' (0x11881)

- Ticket: T-334
- RVA: `0x11881` / VA: `0xdf1881`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 16 instructions
- Body SHA256: `16b2f637914d778a1187a83114444f6c74b204bea4f45b8f6a76e6a5e6448fbe`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0x11881.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11881.txt`

<!-- procedure-contracts: 0x11881 -->

## Observed static contract
- Direct callees observed: 0xecfe1 (FUN_00eccfe1), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeccfe1, 0xdf189f, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 37 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xecfe1 (FUN_00eccfe1), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11881; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00df1881 push ebp
00df1882 mov ebp esp
00df1884 push esi
00df1885 mov esi ecx
00df1887 call 0xeccfe1
00df188c test byte ptr [ebp + 8] 1
00df1890 je 0xdf189f
00df1892 push 0x80
00df1897 push esi
00df1898 call 0xe52e8d
00df189d pop ecx
00df189e pop ecx
00df189f mov eax esi
00df18a1 pop esi
00df18a2 pop ebp
00df18a3 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
