# FUN_00fcb4d2 (0x1eb4d2)

- Ticket: T-653
- RVA: `0x1eb4d2` / VA: `0xfcb4d2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 80 bytes, decoded 80 bytes, 25 instructions
- Body SHA256: `8d5f18eb89779ab32db8127caba968d00b889863de2f086c6634f2957d333980`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-653-0x1eb4d2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eb4d2.txt`

<!-- procedure-contracts: 0x1eb4d2 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x1d0ba0 (FUN_00fb096a)
- Branch census: `{"calls_indirect": 3, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:8, je:4, test:3, push:3, call:3, jmp:2, cmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfcb4f7, 0xfcb521, 0x10f64fe, 0xfcb521, 0xfcb519, 0xfcb4f2

## Supported behavioral claims
A 25-instruction body over 80 retained bytes with 1 observed direct caller. Mnemonic profile: mov:8, je:4, test:3, push:3, call:3, jmp:2, cmp:1, ret:1. Branch census: {"calls_indirect": 3, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1d0ba0 (FUN_00fb096a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eb4d2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00fcb4d2 cmp byte ptr [0x129a58c] 0
00fcb4d9 je 0xfcb4f7
00fcb4db mov ecx dword ptr [0x12a2378]
00fcb4e1 test ecx ecx
00fcb4e3 je 0xfcb521
00fcb4e5 mov eax dword ptr [ecx]
00fcb4e7 push 1
00fcb4e9 call dword ptr [eax + 0x34]
00fcb4ec mov ecx dword ptr [0x12a2378]
00fcb4f2 jmp 0x10f64fe
00fcb4f7 mov ecx dword ptr [0x12a2380]
00fcb4fd test ecx ecx
00fcb4ff je 0xfcb521
00fcb501 mov eax dword ptr [ecx]
00fcb503 push 1
00fcb505 call dword ptr [eax + 0x34]
00fcb508 mov ecx dword ptr [0x12a2374]
00fcb50e test ecx ecx
00fcb510 je 0xfcb519
00fcb512 mov eax dword ptr [ecx]
00fcb514 push 1
00fcb516 call dword ptr [eax + 0x34]
00fcb519 mov ecx dword ptr [0x12a2380]
00fcb51f jmp 0xfcb4f2
00fcb521 ret
```

## Acceptance
The per-RVA result in [acceptance-t653.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t653.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-653` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
