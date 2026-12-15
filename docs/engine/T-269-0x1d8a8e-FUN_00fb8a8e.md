# FUN_00fb8a8e (0x1d8a8e)

- Ticket: T-269
- RVA: `0x1d8a8e` / VA: `0xfb8a8e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 15 instructions
- Body SHA256: `97ba226df64729f9b2e675f9d4e47740787b9d62cf0a2052f9f948ecd02b9632`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-269-0x1d8a8e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d8a8e.txt`

<!-- procedure-contracts: 0x1d8a8e -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x72e5d (FUN_00e52e5d), 0x1d89fb (FUN_00fb89fb), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0xfc64f (FUN_00edc636)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:4, call:4, push:2, cmp:1, jne:1, pop:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11248ef, 0xe539f5, 0xfb8abe, 0xe52e5d, 0xfb89fb, 0xe539be

## Supported behavioral claims
This body a 15-instruction body over 54 retained bytes with 1 observed direct callers. Mnemonic profile: mov:4, call:4, push:2, cmp:1, jne:1, pop:1, and:1, ret:1. Branch census: {"calls_direct": 4, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x72e5d (FUN_00e52e5d), 0x1d89fb (FUN_00fb89fb), 0x739be (__EH_epilog3). Direct callers (sample): 0xfc64f (FUN_00edc636). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d8a8e; no runtime behavior is claimed.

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
00fb8a8e push 4
00fb8a90 mov eax 0x11248ef
00fb8a95 call 0xe539f5
00fb8a9a cmp dword ptr [0x129b088] 0
00fb8aa1 jne 0xfb8abe
00fb8aa3 push 1
00fb8aa5 call 0xe52e5d
00fb8aaa pop ecx
00fb8aab mov dword ptr [ebp - 0x10] eax
00fb8aae and dword ptr [ebp - 4] 0
00fb8ab2 mov ecx eax
00fb8ab4 call 0xfb89fb
00fb8ab9 mov dword ptr [0x129b088] eax
00fb8abe call 0xe539be
00fb8ac3 ret
```

## Acceptance
The per-RVA result in [acceptance-t269.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t269.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-269` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
