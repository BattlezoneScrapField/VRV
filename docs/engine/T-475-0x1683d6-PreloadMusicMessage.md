# PreloadMusicMessage (0x1683d6)

- Ticket: T-475
- RVA: `0x1683d6` / VA: `0xf483d6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 26 bytes, decoded 26 bytes, 11 instructions
- Body SHA256: `4ee147b403117e036f67e5a197b7da0e4e40be74e23efc8f54a276a80d42a9e3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-475-0x1683d6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1683d6.txt`

<!-- procedure-contracts: 0x1683d6 -->

## Observed static contract
- Direct callees observed: 0x32dd81 (FUN_0110dd81)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_direct": 1}`
- Mnemonic profile: push:3, mov:3, pop:3, call:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x110dd81, 0xed305f

## Supported behavioral claims
A 11-instruction body over 26 retained bytes with 0 observed direct callers. Mnemonic profile: push:3, mov:3, pop:3, call:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_direct": 1}. Resolved callees (sample): 0x32dd81 (FUN_0110dd81). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1683d6; no runtime behavior is claimed.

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
00f483d6 push ebp
00f483d7 mov ebp esp
00f483d9 push 0
00f483db push dword ptr [ebp + 8]
00f483de call 0x110dd81
00f483e3 pop ecx
00f483e4 pop ecx
00f483e5 mov ecx dword ptr [ebp + 8]
00f483e8 mov edx eax
00f483ea pop ebp
00f483eb jmp 0xed305f
```

## Acceptance
The per-RVA result in [acceptance-t475.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t475.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-475` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
