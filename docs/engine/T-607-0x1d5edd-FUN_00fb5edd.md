# FUN_00fb5edd (0x1d5edd)

- Ticket: T-607
- RVA: `0x1d5edd` / VA: `0xfb5edd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 28 bytes, decoded 28 bytes, 9 instructions
- Body SHA256: `c5e4d3d5505881a37300e0c8ed6b005de64082101f1a34891f4356395c7446d4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1d5edd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d5edd.txt`

<!-- procedure-contracts: 0x1d5edd -->

## Observed static contract
- Direct callees observed: 0x1df39d (FUN_00fbf39d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: ret:2, mov:2, call:1, test:1, jns:1, xor:1, imul:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfbf39d, 0xfb5ee9

## Supported behavioral claims
A 9-instruction body over 28 retained bytes with 0 observed direct callers. Mnemonic profile: ret:2, mov:2, call:1, test:1, jns:1, xor:1, imul:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x1df39d (FUN_00fbf39d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d5edd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00fb5edd call 0xfbf39d
00fb5ee2 test eax eax
00fb5ee4 jns 0xfb5ee9
00fb5ee6 xor eax eax
00fb5ee8 ret
00fb5ee9 imul ecx eax 0xf70
00fb5eef mov eax dword ptr [0x129aa54]
00fb5ef4 mov eax dword ptr [ecx + eax + 0x58]
00fb5ef8 ret
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
