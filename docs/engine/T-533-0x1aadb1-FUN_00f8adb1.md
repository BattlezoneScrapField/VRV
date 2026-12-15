# FUN_00f8adb1 (0x1aadb1)

- Ticket: T-533
- RVA: `0x1aadb1` / VA: `0xf8adb1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 42 bytes, decoded 42 bytes, 19 instructions
- Body SHA256: `fe3933da117ac973c19d89b051061db9ac1d467921d11b3416d509a70eb0a6e5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-533-0x1aadb1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1aadb1.txt`

<!-- procedure-contracts: 0x1aadb1 -->

## Observed static contract
- Direct callees observed: 0x2229d7 (FUN_010029d7), 0x2226fd (FUN_010026fd)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:5, pop:3, call:2, test:1, js:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf8add2, 0x10029d7, 0x10026fd

## Supported behavioral claims
A 19-instruction body over 42 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, mov:5, pop:3, call:2, test:1, js:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x2229d7 (FUN_010029d7), 0x2226fd (FUN_010026fd). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1aadb1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00f8adb1 push ebp
00f8adb2 mov ebp esp
00f8adb4 push esi
00f8adb5 mov esi dword ptr [ebp + 8]
00f8adb8 push edi
00f8adb9 mov edi ecx
00f8adbb test esi esi
00f8adbd js 0xf8add2
00f8adbf mov ecx dword ptr [0x12a8e18]
00f8adc5 push esi
00f8adc6 call 0x10029d7
00f8adcb push esi
00f8adcc push eax
00f8adcd call 0x10026fd
00f8add2 mov dword ptr [edi + 4] esi
00f8add5 pop edi
00f8add6 pop esi
00f8add7 pop ebp
00f8add8 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t533.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t533.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-533` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
