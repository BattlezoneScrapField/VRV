# FUN_00defa0d (0xfa0d)

- Ticket: T-334
- RVA: `0xfa0d` / VA: `0xdefa0d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 17 instructions
- Body SHA256: `d9dcf67cfcedeb248ecccd6f052bde8fc12f991ae7f8a46c04501e9ed6f1eada`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xfa0d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfa0d.txt`

<!-- procedure-contracts: 0xfa0d -->

## Observed static contract
- Direct callees observed: 0x1f1fcb (FUN_00fd1fcb), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11c02ac, 0xfd1fcb, 0xdefa31, 0xe52e8d

## Supported behavioral claims
This body a 17-instruction body over 43 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1f1fcb (FUN_00fd1fcb), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfa0d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00defa0d push ebp
00defa0e mov ebp esp
00defa10 push esi
00defa11 mov esi ecx
00defa13 mov dword ptr [esi] 0x11c02ac
00defa19 call 0xfd1fcb
00defa1e test byte ptr [ebp + 8] 1
00defa22 je 0xdefa31
00defa24 push 0xa60
00defa29 push esi
00defa2a call 0xe52e8d
00defa2f pop ecx
00defa30 pop ecx
00defa31 mov eax esi
00defa33 pop esi
00defa34 pop ebp
00defa35 ret 4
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
