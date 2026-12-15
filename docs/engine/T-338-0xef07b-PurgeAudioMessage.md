# PurgeAudioMessage (0xef07b)

- Ticket: T-338
- RVA: `0xef07b` / VA: `0xecf07b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 25 bytes, decoded 25 bytes, 11 instructions
- Body SHA256: `919adb217ee70dd7c73df41cc55e01b5c6445bfa243a4147776ac456d14fa4c1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xef07b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xef07b.txt`

<!-- procedure-contracts: 0xef07b -->

## Observed static contract
- Direct callees observed: 0x32dd81 (FUN_0110dd81)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_direct": 1}`
- Mnemonic profile: push:3, pop:3, mov:2, call:1, xor:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110dd81, 0xed3013

## Supported behavioral claims
This body a 11-instruction body over 25 retained bytes with 0 observed direct callers. Mnemonic profile: push:3, pop:3, mov:2, call:1, xor:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_direct": 1}. Resolved callees (sample): 0x32dd81 (FUN_0110dd81). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xef07b; no runtime behavior is claimed.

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
00ecf07b push ebp
00ecf07c mov ebp esp
00ecf07e push 0
00ecf080 push dword ptr [ebp + 8]
00ecf083 call 0x110dd81
00ecf088 pop ecx
00ecf089 pop ecx
00ecf08a xor edx edx
00ecf08c mov ecx eax
00ecf08e pop ebp
00ecf08f jmp 0xed3013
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
