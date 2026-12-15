# IFace_GetInteger (0x9f945)

- Ticket: T-335
- RVA: `0x9f945` / VA: `0xe7f945`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 25 bytes, decoded 25 bytes, 11 instructions
- Body SHA256: `c251d454c11272641ad4976b31ea90f8d391cc4a15f0d86cb1fe75a577921959`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x9f945.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9f945.txt`

<!-- procedure-contracts: 0x9f945 -->

## Observed static contract
- Direct callees observed: 0x3335b6 (FUN_011135b6)
- Direct callers observed (4 total): 0xfcb88 (unnamed), 0xfcb99 (unnamed), 0xfcbaa (unnamed), 0xfcbbb (unnamed)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, pop:2, push:1, call:1, test:1, jne:1, ret:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11135b6, 0xe7f956, 0x111426b

## Supported behavioral claims
This body a 11-instruction body over 25 retained bytes with 4 observed direct callers. Mnemonic profile: mov:3, pop:2, push:1, call:1, test:1, jne:1, ret:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x3335b6 (FUN_011135b6). Direct callers (sample): 0xfcb88 (unnamed), 0xfcb99 (unnamed), 0xfcbaa (unnamed), 0xfcbbb (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9f945; no runtime behavior is claimed.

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
00e7f945 push ebp
00e7f946 mov ebp esp
00e7f948 mov ecx dword ptr [ebp + 8]
00e7f94b call 0x11135b6
00e7f950 test eax eax
00e7f952 jne 0xe7f956
00e7f954 pop ebp
00e7f955 ret
00e7f956 mov ecx eax
00e7f958 pop ebp
00e7f959 jmp 0x111426b
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
