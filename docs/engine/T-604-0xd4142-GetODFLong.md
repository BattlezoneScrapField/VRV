# GetODFLong (0xd4142)

- Ticket: T-604
- RVA: `0xd4142` / VA: `0xeb4142`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 31 bytes, decoded 31 bytes, 12 instructions
- Body SHA256: `fd3e9465c2d8237642ee9f8aa59ecb5f8f1acc6b045de8e1fa4f7f9d8cd615ca`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4142.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4142.txt`

<!-- procedure-contracts: 0xd4142 -->

## Observed static contract
- Direct callees observed: 0x1096a (FUN_00df096a)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:3, call:1, add:1, movzx:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xdf096a

## Supported behavioral claims
A 12-instruction body over 31 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:3, call:1, add:1, movzx:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x1096a (FUN_00df096a). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4142; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00eb4142 push ebp
00eb4143 mov ebp esp
00eb4145 push dword ptr [ebp + 0x18]
00eb4148 mov edx dword ptr [ebp + 0xc]
00eb414b push dword ptr [ebp + 0x14]
00eb414e mov ecx dword ptr [ebp + 8]
00eb4151 push dword ptr [ebp + 0x10]
00eb4154 call 0xdf096a
00eb4159 add esp 0xc
00eb415c movzx eax al
00eb415f pop ebp
00eb4160 ret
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
