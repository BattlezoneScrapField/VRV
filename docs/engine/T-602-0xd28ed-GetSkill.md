# GetSkill (0xd28ed)

- Ticket: T-602
- RVA: `0xd28ed` / VA: `0xeb28ed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 14 instructions
- Body SHA256: `5efb06af766d819cd0497998656a3c00d69f42fbade435ba5b2073a887fa6c8c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd28ed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd28ed.txt`

<!-- procedure-contracts: 0xd28ed -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:3, pop:2, ret:2, push:1, call:1, test:1, je:1, shr:1, and:1, or:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb290a

## Supported behavioral claims
A 14-instruction body over 34 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, pop:2, ret:2, push:1, call:1, test:1, je:1, shr:1, and:1, or:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd28ed; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00eb28ed push ebp
00eb28ee mov ebp esp
00eb28f0 mov ecx dword ptr [ebp + 8]
00eb28f3 call 0xf36c88
00eb28f8 test eax eax
00eb28fa je 0xeb290a
00eb28fc mov eax dword ptr [eax + 0x46c]
00eb2902 shr eax 8
00eb2905 and eax 3
00eb2908 pop ebp
00eb2909 ret
00eb290a or eax 0xffffffff
00eb290d pop ebp
00eb290e ret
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
