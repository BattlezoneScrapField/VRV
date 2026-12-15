# FUN_00f0eca6 (0x12eca6)

- Ticket: T-338
- RVA: `0x12eca6` / VA: `0xf0eca6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 51 bytes, decoded 51 bytes, 22 instructions
- Body SHA256: `8a92718fbfa857ad52b951dcb50a05d0df94c277eb57679c6fc4543cec9ebaa5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x12eca6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x12eca6.txt`

<!-- procedure-contracts: 0x12eca6 -->

## Observed static contract
- Direct callees observed: 0x173610 (FUN_00f53610)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:6, pop:3, call:2, cmp:1, je:1, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf0eccb, 0x119a6fc, 0xf53610

## Supported behavioral claims
This body a 22-instruction body over 51 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:6, pop:3, call:2, cmp:1, je:1, lea:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x173610 (FUN_00f53610). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x12eca6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00f0eca6 push ebp
00f0eca7 mov ebp esp
00f0eca9 push esi
00f0ecaa mov esi dword ptr [ebp + 8]
00f0ecad push edi
00f0ecae mov edi ecx
00f0ecb0 cmp dword ptr [esi + 8] 0
00f0ecb4 je 0xf0eccb
00f0ecb6 mov edx dword ptr [esi]
00f0ecb8 lea eax [edi + 0x860]
00f0ecbe push 0x119a6fc
00f0ecc3 push 4
00f0ecc5 push eax
00f0ecc6 mov ecx esi
00f0ecc8 call dword ptr [edx + 0x38]
00f0eccb push esi
00f0eccc mov ecx edi
00f0ecce call 0xf53610
00f0ecd3 pop edi
00f0ecd4 pop esi
00f0ecd5 pop ebp
00f0ecd6 ret 4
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
