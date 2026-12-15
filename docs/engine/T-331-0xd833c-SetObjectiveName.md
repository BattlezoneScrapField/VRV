# SetObjectiveName (0xd833c)

- Ticket: T-331
- RVA: `0xd833c` / VA: `0xeb833c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 11 instructions
- Body SHA256: `c5f9ec543ecf139decc53d6c770aa32b50f1338dd5010143f8fe421a7d5b0c3d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xd833c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd833c.txt`

<!-- procedure-contracts: 0xd833c -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x10a9e (FUN_00df0a9e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:2, call:2, test:1, je:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf36c88, 0xeb8355, 0xdf0a9e

## Supported behavioral claims
This body a 11-instruction body over 27 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, push:2, call:2, test:1, je:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x10a9e (FUN_00df0a9e). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd833c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00eb833c push ebp
00eb833d mov ebp esp
00eb833f mov ecx dword ptr [ebp + 8]
00eb8342 call 0xf36c88
00eb8347 test eax eax
00eb8349 je 0xeb8355
00eb834b push dword ptr [ebp + 0xc]
00eb834e mov ecx eax
00eb8350 call 0xdf0a9e
00eb8355 pop ebp
00eb8356 ret
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
