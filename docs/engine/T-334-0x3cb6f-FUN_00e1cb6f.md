# FUN_00e1cb6f (0x3cb6f)

- Ticket: T-334
- RVA: `0x3cb6f` / VA: `0xe1cb6f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 23 instructions
- Body SHA256: `a8f536f331b4a4d84fe98ed453e1a0686265b8d733ea04109eaaabd89b26d638`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0x3cb6f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3cb6f.txt`

<!-- procedure-contracts: 0x3cb6f -->

## Observed static contract
- Direct callees observed: 0x1effd1 (FUN_00fcffd1), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11c0078, 0xfcffd1, 0xe1cba9, 0xe1cb9c, 0xfceb03, 0xe1cba9, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1effd1 (FUN_00fcffd1), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3cb6f; no runtime behavior is claimed.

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
00e1cb6f push ebp
00e1cb70 mov ebp esp
00e1cb72 push esi
00e1cb73 mov esi ecx
00e1cb75 mov dword ptr [esi] 0x11c0078
00e1cb7b call 0xfcffd1
00e1cb80 test byte ptr [ebp + 8] 1
00e1cb84 je 0xe1cba9
00e1cb86 test byte ptr [ebp + 8] 4
00e1cb8a jne 0xe1cb9c
00e1cb8c and dword ptr [esi + 0x2e0] 0
00e1cb93 mov ecx esi
00e1cb95 call 0xfceb03
00e1cb9a jmp 0xe1cba9
00e1cb9c push 0x420
00e1cba1 push esi
00e1cba2 call 0xdeabb0
00e1cba7 pop ecx
00e1cba8 pop ecx
00e1cba9 mov eax esi
00e1cbab pop esi
00e1cbac pop ebp
00e1cbad ret 4
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
