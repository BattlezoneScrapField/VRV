# FUN_00f6dacc (0x18dacc)

- Ticket: T-519
- RVA: `0x18dacc` / VA: `0xf6dacc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 23 instructions
- Body SHA256: `d7f65f4d620ed4307260a3f0259200cfc7bf48e89c3091432a8012f624720322`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-519-0x18dacc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18dacc.txt`

<!-- procedure-contracts: 0x18dacc -->

## Observed static contract
- Direct callees observed: 0x1564a1 (FUN_00f364a1), 0x1ef7e1 (FUN_00fcf7e1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:8, mov:4, pop:3, call:2, test:2, je:2, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0xf364a1, 0xf6daf8, 0xfcf7e1, 0xf6db09, 0xfcf7e1

## Supported behavioral claims
A 23-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: push:8, mov:4, pop:3, call:2, test:2, je:2, jmp:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1564a1 (FUN_00f364a1), 0x1ef7e1 (FUN_00fcf7e1). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x18dacc; no runtime behavior is claimed.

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
00f6dacc push ebp
00f6dacd mov ebp esp
00f6dacf push esi
00f6dad0 push dword ptr [ebp + 0x10]
00f6dad3 mov esi ecx
00f6dad5 push dword ptr [ebp + 0xc]
00f6dad8 push dword ptr [ebp + 8]
00f6dadb call 0xf364a1
00f6dae0 mov ecx dword ptr [esi + 0x878]
00f6dae6 test ecx ecx
00f6dae8 je 0xf6daf8
00f6daea push dword ptr [ebp + 0x10]
00f6daed push dword ptr [ebp + 0xc]
00f6daf0 push dword ptr [ebp + 8]
00f6daf3 call 0xfcf7e1
00f6daf8 mov ecx dword ptr [esi + 0x87c]
00f6dafe pop esi
00f6daff test ecx ecx
00f6db01 je 0xf6db09
00f6db03 pop ebp
00f6db04 jmp 0xfcf7e1
00f6db09 pop ebp
00f6db0a ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t519.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t519.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-519` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
