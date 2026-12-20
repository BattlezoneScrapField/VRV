# GetODFString (0xd402a)

- Ticket: T-604
- RVA: `0xd402a` / VA: `0xeb402a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 13 instructions
- Body SHA256: `dc41e6e4fa03ef70363106891c63a68030f3e2e19694952473406de814427ad4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd402a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd402a.txt`

<!-- procedure-contracts: 0xd402a -->

## Observed static contract
- Direct callees observed: 0x108e5 (FUN_00df08e5)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:3, call:1, add:1, movzx:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0xdf08e5

## Supported behavioral claims
A 13-instruction body over 34 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:3, call:1, add:1, movzx:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x108e5 (FUN_00df08e5). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd402a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00eb402a push ebp
00eb402b mov ebp esp
00eb402d push dword ptr [ebp + 0x1c]
00eb4030 mov edx dword ptr [ebp + 0xc]
00eb4033 push dword ptr [ebp + 0x18]
00eb4036 mov ecx dword ptr [ebp + 8]
00eb4039 push dword ptr [ebp + 0x14]
00eb403c push dword ptr [ebp + 0x10]
00eb403f call 0xdf08e5
00eb4044 add esp 0x10
00eb4047 movzx eax al
00eb404a pop ebp
00eb404b ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
