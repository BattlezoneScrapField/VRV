# GetCurrentCommandWhere (0xd265e)

- Ticket: T-602
- RVA: `0xd265e` / VA: `0xeb265e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 18 instructions
- Body SHA256: `72005f043da9cc88d24090ad064b0288a2577a07df4bd4c33b1f2bf6b01136b5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd265e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd265e.txt`

<!-- procedure-contracts: 0xd265e -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x155708 (FUN_00f35708)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:5, and:3, push:2, call:2, pop:2, ret:2, test:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xdeb37d, 0xeb267d, 0xf35708

## Supported behavioral claims
A 18-instruction body over 46 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, and:3, push:2, call:2, pop:2, ret:2, test:1, jne:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x155708 (FUN_00f35708). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd265e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00eb265e push ebp
00eb265f mov ebp esp
00eb2661 mov ecx dword ptr [ebp + 0xc]
00eb2664 call 0xdeb37d
00eb2669 test eax eax
00eb266b jne 0xeb267d
00eb266d mov eax dword ptr [ebp + 8]
00eb2670 and dword ptr [eax] 0
00eb2673 and dword ptr [eax + 4] 0
00eb2677 and dword ptr [eax + 8] 0
00eb267b pop ebp
00eb267c ret
00eb267d push dword ptr [ebp + 8]
00eb2680 mov ecx eax
00eb2682 call 0xf35708
00eb2687 mov eax dword ptr [ebp + 8]
00eb268a pop ebp
00eb268b ret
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
