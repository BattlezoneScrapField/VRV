# FUN_00e51efc (0x71efc)

- Ticket: T-338
- RVA: `0x71efc` / VA: `0xe51efc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 25 instructions
- Body SHA256: `2eeb278ca159dca170a807736e94fb335c1e9d4fe1b439c2618adc4e903573c7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x71efc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x71efc.txt`

<!-- procedure-contracts: 0x71efc -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x71ccd (FUN_00e51cb0)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:8, and:4, or:3, push:2, cmove:2, pop:2, not:1, shl:1, cmovne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: none

## Supported behavioral claims
This body a 25-instruction body over 55 retained bytes with 1 observed direct callers. Mnemonic profile: mov:8, and:4, or:3, push:2, cmove:2, pop:2, not:1, shl:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x71ccd (FUN_00e51cb0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x71efc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00e51efc push ebp
00e51efd mov ebp esp
00e51eff push ebx
00e51f00 mov ebx dword ptr [ebp + 8]
00e51f03 mov ecx ebx
00e51f05 not ecx
00e51f07 mov eax ebx
00e51f09 and ecx 1
00e51f0c shl ecx 2
00e51f0f mov edx ecx
00e51f11 or edx 2
00e51f14 and al 2
00e51f16 mov eax ebx
00e51f18 cmovne edx ecx
00e51f1b mov ecx edx
00e51f1d or ecx 8
00e51f20 and al 8
00e51f22 cmove ecx edx
00e51f25 mov eax ecx
00e51f27 or eax 0x10
00e51f2a and bl 4
00e51f2d pop ebx
00e51f2e cmove eax ecx
00e51f31 pop ebp
00e51f32 ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
