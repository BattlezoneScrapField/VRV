# FUN_00e31bcd (0x51bcd)

- Ticket: T-332
- RVA: `0x51bcd` / VA: `0xe31bcd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 38 bytes, decoded 38 bytes, 16 instructions
- Body SHA256: `1fe570c66ea4a65ace9801a21522fe192541feb8e263c38fff095b23355382ff`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x51bcd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x51bcd.txt`

<!-- procedure-contracts: 0x51bcd -->

## Observed static contract
- Direct callees observed: 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, test:1, je:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11d0f88, 0xe31bec, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 38 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, test:1, je:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x51bcd; no runtime behavior is claimed.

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
00e31bcd push ebp
00e31bce mov ebp esp
00e31bd0 test byte ptr [ebp + 8] 1
00e31bd4 push esi
00e31bd5 mov esi ecx
00e31bd7 mov dword ptr [esi] 0x11d0f88
00e31bdd je 0xe31bec
00e31bdf push 0xafc9c
00e31be4 push esi
00e31be5 call 0xe52e8d
00e31bea pop ecx
00e31beb pop ecx
00e31bec mov eax esi
00e31bee pop esi
00e31bef pop ebp
00e31bf0 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
