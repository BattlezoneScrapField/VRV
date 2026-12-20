# IsBusy (0xd229d)

- Ticket: T-602
- RVA: `0xd229d` / VA: `0xeb229d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 89 bytes, decoded 89 bytes, 30 instructions
- Body SHA256: `dcd93aebaa97940979f579284152149ecc680f6f6e8d64b22f4a39ccb7c04a6f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd229d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd229d.txt`

<!-- procedure-contracts: 0xd229d -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 6, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:5, pop:5, cmp:5, je:4, jmp:4, jne:2, push:1, call:1, test:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb22b2, 0xeb22f0, 0xeb22ea, 0xeb22e4, 0xeb22de, 0xeb22ae, 0xdeab90

## Supported behavioral claims
A 30-instruction body over 89 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, pop:5, cmp:5, je:4, jmp:4, jne:2, push:1, call:1, test:1, xor:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 6, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd229d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00eb229d push ebp
00eb229e mov ebp esp
00eb22a0 mov ecx dword ptr [ebp + 8]
00eb22a3 call 0xdeb37d
00eb22a8 mov ecx eax
00eb22aa test ecx ecx
00eb22ac jne 0xeb22b2
00eb22ae xor al al
00eb22b0 pop ebp
00eb22b1 ret
00eb22b2 mov eax dword ptr [ecx + 0x478]
00eb22b8 mov eax dword ptr [eax + 0x20]
00eb22bb cmp eax 0x41524d52
00eb22c0 je 0xeb22f0
00eb22c2 cmp eax 0x434e5354
00eb22c7 je 0xeb22ea
00eb22c9 cmp eax 0x434e5454
00eb22ce je 0xeb22e4
00eb22d0 cmp eax 0x46414354
00eb22d5 je 0xeb22de
00eb22d7 cmp eax 0x52435943
00eb22dc jne 0xeb22ae
00eb22de pop ebp
00eb22df jmp 0xdeab90
00eb22e4 pop ebp
00eb22e5 jmp 0xdee6b6
00eb22ea pop ebp
00eb22eb jmp 0xdee4c1
00eb22f0 pop ebp
00eb22f1 jmp 0xdece47
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
