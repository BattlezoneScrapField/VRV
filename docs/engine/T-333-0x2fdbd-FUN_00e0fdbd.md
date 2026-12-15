# FUN_00e0fdbd (0x2fdbd)

- Ticket: T-333
- RVA: `0x2fdbd` / VA: `0xe0fdbd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 23 instructions
- Body SHA256: `6d98d79bd31fd7aa31b5dbc3da5dcff93659357ebf50ea3b2c51817028caaa00`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x2fdbd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2fdbd.txt`

<!-- procedure-contracts: 0x2fdbd -->

## Observed static contract
- Direct callees observed: 0x2041c2 (FUN_00fe41c2), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11b7554, 0xfe41c2, 0xe0fdf7, 0xe0fdea, 0xfceb03, 0xe0fdf7, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2041c2 (FUN_00fe41c2), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2fdbd; no runtime behavior is claimed.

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
00e0fdbd push ebp
00e0fdbe mov ebp esp
00e0fdc0 push esi
00e0fdc1 mov esi ecx
00e0fdc3 mov dword ptr [esi] 0x11b7554
00e0fdc9 call 0xfe41c2
00e0fdce test byte ptr [ebp + 8] 1
00e0fdd2 je 0xe0fdf7
00e0fdd4 test byte ptr [ebp + 8] 4
00e0fdd8 jne 0xe0fdea
00e0fdda and dword ptr [esi + 0x2e0] 0
00e0fde1 mov ecx esi
00e0fde3 call 0xfceb03
00e0fde8 jmp 0xe0fdf7
00e0fdea push 0x4d0
00e0fdef push esi
00e0fdf0 call 0xdeabb0
00e0fdf5 pop ecx
00e0fdf6 pop ecx
00e0fdf7 mov eax esi
00e0fdf9 pop esi
00e0fdfa pop ebp
00e0fdfb ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
