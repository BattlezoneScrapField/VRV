# FUN_00fbd4fa (0x1dd4fa)

- Ticket: T-549
- RVA: `0x1dd4fa` / VA: `0xfbd4fa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 10 instructions
- Body SHA256: `f1e447d1349a48f666748cd658ab43ba7a66133d4fbfa48f7b8095bf91f43014`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-549-0x1dd4fa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dd4fa.txt`

<!-- procedure-contracts: 0x1dd4fa -->

## Observed static contract
- Direct callees observed: 0x207695 (FUN_00fe7695)
- Direct callers observed (3 total): 0x1de2d0 (FUN_00fbe2cf), 0x1de6a1 (FUN_00fbe63c), 0x1deb05 (FUN_00fbea82)
- Branch census: `{"calls_direct": 1, "jumps_indirect": 1}`
- Mnemonic profile: mov:7, xor:1, call:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123dc48, 0xfe7695

## Supported behavioral claims
A 10-instruction body over 46 retained bytes with 3 observed direct callers. Mnemonic profile: mov:7, xor:1, call:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_indirect": 1}. Resolved callees (sample): 0x207695 (FUN_00fe7695). Direct callers (sample): 0x1de2d0 (FUN_00fbe2cf), 0x1de6a1 (FUN_00fbe63c), 0x1deb05 (FUN_00fbea82). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dd4fa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00fbd4fa xor eax eax
00fbd4fc mov dword ptr [0x123dc48] 0xfffffc22
00fbd506 mov byte ptr [0x12a1a56] 0xfc
00fbd50d mov byte ptr [0x12a1a57] al
00fbd512 mov byte ptr [0x12a1a54] al
00fbd517 mov byte ptr [0x12a1a55] al
00fbd51c call 0xfe7695
00fbd521 mov ecx eax
00fbd523 mov edx dword ptr [eax]
00fbd525 jmp dword ptr [edx + 4]
```

## Acceptance
The per-RVA result in [acceptance-t549.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t549.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-549` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
