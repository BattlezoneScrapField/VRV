# GetDeaths (0xd5f43)

- Ticket: T-605
- RVA: `0xd5f43` / VA: `0xeb5f43`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 29 bytes, decoded 29 bytes, 11 instructions
- Body SHA256: `36713d0ae617a714bbe2ae2f586744cd77271f82ad479bf8112ee0534ca46c6a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5f43.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5f43.txt`

<!-- procedure-contracts: 0xd5f43 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, pop:2, push:1, call:1, test:1, jne:1, ret:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb5f54, 0xfb5ea5

## Supported behavioral claims
A 11-instruction body over 29 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, pop:2, push:1, call:1, test:1, jne:1, ret:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5f43; no runtime behavior is claimed.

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
00eb5f43 push ebp
00eb5f44 mov ebp esp
00eb5f46 mov ecx dword ptr [ebp + 8]
00eb5f49 call 0xf36c88
00eb5f4e test eax eax
00eb5f50 jne 0xeb5f54
00eb5f52 pop ebp
00eb5f53 ret
00eb5f54 mov ecx dword ptr [eax + 0x420]
00eb5f5a pop ebp
00eb5f5b jmp 0xfb5ea5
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
