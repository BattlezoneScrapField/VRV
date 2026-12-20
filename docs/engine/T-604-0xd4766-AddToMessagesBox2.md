# AddToMessagesBox2 (0xd4766)

- Ticket: T-604
- RVA: `0xd4766` / VA: `0xeb4766`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 22 bytes, decoded 22 bytes, 11 instructions
- Body SHA256: `80cead0ece2f14e495c33cf3e9fb03d5e5654fd54a7510b005d03271696d5509`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4766.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4766.txt`

<!-- procedure-contracts: 0xd4766 -->

## Observed static contract
- Direct callees observed: 0x1eba04 (FUN_00fcba04)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:2, pop:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfcba04

## Supported behavioral claims
A 11-instruction body over 22 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:2, pop:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x1eba04 (FUN_00fcba04). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4766; no runtime behavior is claimed.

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
00eb4766 push ebp
00eb4767 mov ebp esp
00eb4769 mov eax dword ptr [ebp + 0xc]
00eb476c push ecx
00eb476d mov ecx esp
00eb476f mov dword ptr [ecx] eax
00eb4771 mov ecx dword ptr [ebp + 8]
00eb4774 call 0xfcba04
00eb4779 pop ecx
00eb477a pop ebp
00eb477b ret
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
