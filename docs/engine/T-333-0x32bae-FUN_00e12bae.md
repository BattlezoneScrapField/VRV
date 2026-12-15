# FUN_00e12bae (0x32bae)

- Ticket: T-333
- RVA: `0x32bae` / VA: `0xe12bae`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 16 instructions
- Body SHA256: `221660de21b9925e10e13b350a11d81452d1a44878bfd305a56bbe726271a518`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x32bae.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x32bae.txt`

<!-- procedure-contracts: 0x32bae -->

## Observed static contract
- Direct callees observed: 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, test:1, je:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11bc1b0, 0xe12bca, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 35 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, test:1, je:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x32bae; no runtime behavior is claimed.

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
00e12bae push ebp
00e12baf mov ebp esp
00e12bb1 test byte ptr [ebp + 8] 1
00e12bb5 push esi
00e12bb6 mov esi ecx
00e12bb8 mov dword ptr [esi] 0x11bc1b0
00e12bbe je 0xe12bca
00e12bc0 push 4
00e12bc2 push esi
00e12bc3 call 0xe52e8d
00e12bc8 pop ecx
00e12bc9 pop ecx
00e12bca mov eax esi
00e12bcc pop esi
00e12bcd pop ebp
00e12bce ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
