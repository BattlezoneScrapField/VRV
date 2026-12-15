# FUN_00e1b6fa (0x3b6fa)

- Ticket: T-338
- RVA: `0x3b6fa` / VA: `0xe1b6fa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 23 instructions
- Body SHA256: `06af151585d68d5e477c3cfc4f2a9b0237df6bba77d7fdc78b980f7d49043deb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x3b6fa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3b6fa.txt`

<!-- procedure-contracts: 0x3b6fa -->

## Observed static contract
- Direct callees observed: 0x22ee0b (FUN_0100ee0b), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:5, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11bf620, 0x100ee0b, 0xe1b72e, 0xe1b724, 0x110c88b, 0xe1b72e, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 59 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:5, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x22ee0b (FUN_0100ee0b), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3b6fa; no runtime behavior is claimed.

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
00e1b6fa push ebp
00e1b6fb mov ebp esp
00e1b6fd push esi
00e1b6fe mov esi ecx
00e1b700 mov dword ptr [esi] 0x11bf620
00e1b706 call 0x100ee0b
00e1b70b test byte ptr [ebp + 8] 1
00e1b70f je 0xe1b72e
00e1b711 test byte ptr [ebp + 8] 4
00e1b715 jne 0xe1b724
00e1b717 push esi
00e1b718 mov ecx 0x185fee0
00e1b71d call 0x110c88b
00e1b722 jmp 0xe1b72e
00e1b724 push 0x60
00e1b726 push esi
00e1b727 call 0xdeabb0
00e1b72c pop ecx
00e1b72d pop ecx
00e1b72e mov eax esi
00e1b730 pop esi
00e1b731 pop ebp
00e1b732 ret 4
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
