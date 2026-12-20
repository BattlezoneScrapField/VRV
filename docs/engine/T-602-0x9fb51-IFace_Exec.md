# IFace_Exec (0x9fb51)

- Ticket: T-602
- RVA: `0x9fb51` / VA: `0xe7fb51`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 111 bytes, decoded 111 bytes, 36 instructions
- Body SHA256: `eccad4a17ac91c44b41883488ea302b39cbe8c0264a65e4be8220d09d5d61b0a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0x9fb51.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9fb51.txt`

<!-- procedure-contracts: 0x9fb51 -->

## Observed static contract
- Direct callees observed: 0x11e1f8 (FUN_00efe1f8), 0x70dd8 (FUN_00e50dd8), 0x72e4c (__security_check_cookie)
- Direct callers observed (4 total): 0xafb4c (FUN_00e8f9dc), 0xafb5d (FUN_00e8f9dc), 0xafb6e (FUN_00e8f9dc), 0xb1387 (FUN_00e9129b)
- Branch census: `{"calls_direct": 3, "calls_indirect": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:11, mov:7, call:5, lea:3, xor:2, add:2, sub:1, test:1, je:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x123c034, 0x1133958, 0x11335f0, 0xe7fba3, 0xefe1f8, 0xe50c57, 0xe50dd8, 0xe52e4c

## Supported behavioral claims
A 36-instruction body over 111 retained bytes with 4 observed direct callers. Mnemonic profile: push:11, mov:7, call:5, lea:3, xor:2, add:2, sub:1, test:1, je:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 3, "calls_indirect": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x11e1f8 (FUN_00efe1f8), 0x70dd8 (FUN_00e50dd8), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xafb4c (FUN_00e8f9dc), 0xafb5d (FUN_00e8f9dc), 0xafb6e (FUN_00e8f9dc), 0xb1387 (FUN_00e9129b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9fb51; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00e7fb51 push ebp
00e7fb52 mov ebp esp
00e7fb54 sub esp 0x110
00e7fb5a mov eax dword ptr [0x123c034]
00e7fb5f xor eax ebp
00e7fb61 mov dword ptr [ebp - 8] eax
00e7fb64 push esi
00e7fb65 mov esi dword ptr [ebp + 8]
00e7fb68 lea eax [ebp - 0x10c]
00e7fb6e push -1
00e7fb70 push esi
00e7fb71 push 0x100
00e7fb76 push eax
00e7fb77 call dword ptr [0x1133958]
00e7fb7d lea eax [ebp - 0x10c]
00e7fb83 push 0x2e
00e7fb85 push eax
00e7fb86 call dword ptr [0x11335f0]
00e7fb8c add esp 0x18
00e7fb8f test eax eax
00e7fb91 je 0xe7fba3
00e7fb93 lea ecx [ebp - 0x10c]
00e7fb99 mov byte ptr [eax] 0
00e7fb9c call 0xefe1f8
00e7fba1 mov esi eax
00e7fba3 push 1
00e7fba5 push 0xe50c57
00e7fbaa push esi
00e7fbab call 0xe50dd8
00e7fbb0 mov ecx dword ptr [ebp - 8]
00e7fbb3 add esp 0xc
00e7fbb6 xor ecx ebp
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
