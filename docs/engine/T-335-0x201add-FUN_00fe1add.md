# FUN_00fe1add (0x201add)

- Ticket: T-335
- RVA: `0x201add` / VA: `0xfe1add`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 50 bytes, decoded 50 bytes, 23 instructions
- Body SHA256: `c296ec84b26a11d6d0e9d9134115d4911ba43e2363d7eb00ab56914f887716a3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x201add.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x201add.txt`

<!-- procedure-contracts: 0x201add -->

## Observed static contract
- Direct callees observed: 0x2045d3 (FUN_00fe45d3)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:8, mov:6, pop:4, call:2, lea:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x119b1f8, 0xfe45d3

## Supported behavioral claims
This body a 23-instruction body over 50 retained bytes with 0 observed direct callers. Mnemonic profile: push:8, mov:6, pop:4, call:2, lea:1, and:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x2045d3 (FUN_00fe45d3). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x201add; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00fe1add push ebp
00fe1ade mov ebp esp
00fe1ae0 push ebx
00fe1ae1 push esi
00fe1ae2 push edi
00fe1ae3 mov edi dword ptr [ebp + 8]
00fe1ae6 mov ebx ecx
00fe1ae8 push 0x119b1f8
00fe1aed push 4
00fe1aef mov ecx edi
00fe1af1 mov eax dword ptr [edi]
00fe1af3 lea esi [ebx + 0x4b0]
00fe1af9 push esi
00fe1afa call dword ptr [eax + 0x5c]
00fe1afd and dword ptr [esi] 0
00fe1b00 mov ecx ebx
00fe1b02 push edi
00fe1b03 call 0xfe45d3
00fe1b08 pop edi
00fe1b09 pop esi
00fe1b0a pop ebx
00fe1b0b pop ebp
00fe1b0c ret 4
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
