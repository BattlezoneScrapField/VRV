# PreloadAudioMessage (0xef061)

- Ticket: T-338
- RVA: `0xef061` / VA: `0xecf061`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 26 bytes, decoded 26 bytes, 11 instructions
- Body SHA256: `99bf8d161008947731b6af14f08806cccacf1fb5f9c7cbcbf993992259df6ef5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xef061.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xef061.txt`

<!-- procedure-contracts: 0xef061 -->

## Observed static contract
- Direct callees observed: 0x32dd81 (FUN_0110dd81)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_direct": 1}`
- Mnemonic profile: push:3, mov:3, pop:3, call:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x110dd81, 0xed305f

## Supported behavioral claims
This body a 11-instruction body over 26 retained bytes with 0 observed direct callers. Mnemonic profile: push:3, mov:3, pop:3, call:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_direct": 1}. Resolved callees (sample): 0x32dd81 (FUN_0110dd81). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xef061; no runtime behavior is claimed.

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
00ecf061 push ebp
00ecf062 mov ebp esp
00ecf064 push 0
00ecf066 push dword ptr [ebp + 8]
00ecf069 call 0x110dd81
00ecf06e pop ecx
00ecf06f pop ecx
00ecf070 mov ecx dword ptr [ebp + 8]
00ecf073 mov edx eax
00ecf075 pop ebp
00ecf076 jmp 0xed305f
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
