# FUN_00e0debc (0x2debc)

- Ticket: T-330
- RVA: `0x2debc` / VA: `0xe0debc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 100 bytes, decoded 100 bytes, 39 instructions
- Body SHA256: `d24b864b7f9e8cde315207c15010ef15dfae87b6532d6f90de54660135683980`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x2debc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2debc.txt`

<!-- procedure-contracts: 0x2debc -->

## Observed static contract
- Direct callees observed: 0x2e426 (FUN_00e0e426), 0x2e252 (FUN_00e0e252), 0x2e00f (FUN_00e0e00f), 0x2dfbb (FUN_00e0dfbb), 0x2e065 (FUN_00e0e065), 0x2e372 (FUN_00e0e372), 0x2e0c3 (FUN_00e0e0c3)
- Direct callers observed (3 total): 0x2dab6 (FUN_00e0da4f), 0x2e2fc (FUN_00e0e252), 0x2e3f6 (FUN_00e0e372)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 6, "jumps_direct": 6, "returns": 1}`
- Mnemonic profile: call:7, push:6, cmp:6, je:6, jmp:6, mov:5, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xe0df0f, 0xe0df08, 0xe0df01, 0xe0defa, 0xe0def3, 0xe0deec, 0xe0e426, 0xe0df1a

## Supported behavioral claims
This body a 39-instruction body over 100 retained bytes with 3 observed direct callers. Mnemonic profile: call:7, push:6, cmp:6, je:6, jmp:6, mov:5, and:1, pop:1. Branch census: {"calls_direct": 7, "jumps_conditional": 6, "jumps_direct": 6, "returns": 1}. Resolved callees (sample): 0x2e426 (FUN_00e0e426), 0x2e252 (FUN_00e0e252), 0x2e00f (FUN_00e0e00f), 0x2dfbb (FUN_00e0dfbb), 0x2e065 (FUN_00e0e065), 0x2e372 (FUN_00e0e372). Direct callers (sample): 0x2dab6 (FUN_00e0da4f), 0x2e2fc (FUN_00e0e252), 0x2e3f6 (FUN_00e0e372). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2debc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00e0debc push ebp
00e0debd mov ebp esp
00e0debf and esp 0xfffffff8
00e0dec2 mov edx dword ptr [ebp + 8]
00e0dec5 mov eax dword ptr [edx]
00e0dec7 mov al byte ptr [eax]
00e0dec9 cmp al 0x22
00e0decb je 0xe0df0f
00e0decd push dword ptr [ebp + 0xc]
00e0ded0 push edx
00e0ded1 cmp al 0x5b
00e0ded3 je 0xe0df08
00e0ded5 cmp al 0x66
00e0ded7 je 0xe0df01
00e0ded9 cmp al 0x6e
00e0dedb je 0xe0defa
00e0dedd cmp al 0x74
00e0dedf je 0xe0def3
00e0dee1 cmp al 0x7b
00e0dee3 je 0xe0deec
00e0dee5 call 0xe0e426
00e0deea jmp 0xe0df1a
00e0deec call 0xe0e252
00e0def1 jmp 0xe0df1a
00e0def3 call 0xe0e00f
00e0def8 jmp 0xe0df1a
00e0defa call 0xe0dfbb
00e0deff jmp 0xe0df1a
00e0df01 call 0xe0e065
00e0df06 jmp 0xe0df1a
00e0df08 call 0xe0e372
00e0df0d jmp 0xe0df1a
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
