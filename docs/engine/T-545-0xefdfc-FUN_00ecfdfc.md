# FUN_00ecfdfc (0xefdfc)

- Ticket: T-545
- RVA: `0xefdfc` / VA: `0xecfdfc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 86 bytes, decoded 86 bytes, 26 instructions
- Body SHA256: `b075c4605a66c0852d5444e986d9f7fdf3e7bf36e576ef664c91c19d1c4b3106`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-545-0xefdfc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xefdfc.txt`

<!-- procedure-contracts: 0xefdfc -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0xefd91 (FUN_00ecfd67)
- Branch census: `{"jumps_conditional": 3, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:13, sub:3, je:3, jmp:3, push:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xecfe3b, 0xecfe2e, 0xecfe21, 0x11912c4, 0xecfe46, 0x118852c, 0xecfe46, 0x11912d0

## Supported behavioral claims
A 26-instruction body over 86 retained bytes with 1 observed direct caller. Mnemonic profile: mov:13, sub:3, je:3, jmp:3, push:1, add:1, pop:1, ret:1. Branch census: {"jumps_conditional": 3, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xefd91 (FUN_00ecfd67). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xefdfc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00ecfdfc push ebp
00ecfdfd mov ebp esp
00ecfdff mov eax dword ptr [ecx + 0x2ec]
00ecfe05 sub eax 0xf
00ecfe08 je 0xecfe3b
00ecfe0a sub eax 1
00ecfe0d je 0xecfe2e
00ecfe0f sub eax 1
00ecfe12 je 0xecfe21
00ecfe14 mov ecx dword ptr [ecx + 0x478]
00ecfe1a mov eax 0x11912c4
00ecfe1f jmp 0xecfe46
00ecfe21 mov ecx dword ptr [ecx + 0x400]
00ecfe27 mov eax 0x118852c
00ecfe2c jmp 0xecfe46
00ecfe2e mov ecx dword ptr [ecx + 0x41c]
00ecfe34 mov eax 0x11912d0
00ecfe39 jmp 0xecfe46
00ecfe3b mov ecx dword ptr [ecx + 0x4a0]
00ecfe41 mov eax 0x11912dc
00ecfe46 mov dword ptr [edx] eax
00ecfe48 add ecx 0x28
00ecfe4b mov eax dword ptr [ebp + 8]
00ecfe4e mov dword ptr [eax] ecx
00ecfe50 pop ebp
00ecfe51 ret
```

## Acceptance
The per-RVA result in [acceptance-t545.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t545.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-545` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
