# FUN_00f74ece (0x194ece)

- Ticket: T-565
- RVA: `0x194ece` / VA: `0xf74ece`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 360 bytes, decoded 360 bytes, 117 instructions
- Body SHA256: `8c9f12d6f10aa1db3f8c59ca4ed39628a32b82c6a7fcb9a941011e7b7d310895`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-565-0x194ece.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x194ece.txt`

<!-- procedure-contracts: 0x194ece -->

## Observed static contract
- Direct callees observed: 0x195036 (FUN_00f75036)
- Direct callers observed (1 total): 0x195aa1 (FUN_00f75a5d)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 10, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:46, push:9, and:9, add:8, pop:8, jne:6, sub:5, test:5, lea:5, je:4, shr:3, cmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 15
- Image immediates referenced: 0xf74ef0, 0xf75036, 0xf75031, 0x1248780, 0xf74f53, 0xf74f0f, 0xf74efe, 0x12488d0

## Supported behavioral claims
A 117-instruction body over 360 retained bytes with 1 observed direct caller. Mnemonic profile: mov:46, push:9, and:9, add:8, pop:8, jne:6, sub:5, test:5, lea:5, je:4, shr:3, cmp:1. Branch census: {"calls_direct": 1, "jumps_conditional": 10, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x195036 (FUN_00f75036). Direct callers (sample): 0x195aa1 (FUN_00f75a5d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x194ece; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 117 instructions)
```asm
00f74ece push ebp
00f74ecf mov ebp esp
00f74ed1 mov edx dword ptr [0x12a2ec0]
00f74ed7 sub esp 0x14
00f74eda cmp dword ptr [edx + 0x10b8] 0
00f74ee1 push ebx
00f74ee2 push esi
00f74ee3 push edi
00f74ee4 jne 0xf74ef0
00f74ee6 call 0xf75036
00f74eeb jmp 0xf75031
00f74ef0 push 4
00f74ef2 add edx 0x10bc
00f74ef8 mov esi 0x1248780
00f74efd pop ebx
00f74efe mov eax dword ptr [edx]
00f74f00 add edx 4
00f74f03 and dword ptr [esi] 0
00f74f06 push 2
00f74f08 mov dword ptr [esi - 0x28] eax
00f74f0b pop eax
00f74f0c mov dword ptr [ebp - 4] eax
00f74f0f mov ecx dword ptr [edx]
00f74f11 mov edi ecx
00f74f13 mov dword ptr [ebp - 0xc] ecx
00f74f16 and edi 0xf
00f74f19 je 0xf74f53
00f74f1b mov eax dword ptr [esi]
00f74f1d mov ecx eax
00f74f1f add ecx ecx
00f74f21 inc eax
00f74f22 test byte ptr [ebp - 0xc] 0x10
```

## Acceptance
The per-RVA result in [acceptance-t565.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t565.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-565` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
