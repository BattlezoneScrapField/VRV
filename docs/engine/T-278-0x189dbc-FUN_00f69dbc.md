# FUN_00f69dbc (0x189dbc)

- Ticket: T-278
- RVA: `0x189dbc` / VA: `0xf69dbc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 419 bytes, decoded 419 bytes, 119 instructions
- Body SHA256: `563accd5cc4490db766fdd6b642683ab5bb04ca1f9d60b580b784c2da12a4d65`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-278-0x189dbc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x189dbc.txt`

<!-- procedure-contracts: 0x189dbc -->

## Observed static contract
- Direct callees observed: 0x2b7d70 (FUN_01097d70), 0x15cce7 (FUN_00f3cce7), 0x1effc2 (FUN_00fcffc2), 0x151e3c (FUN_00f31e3c), 0xa0621 (FUN_00e80621), 0x13caad (FUN_00f1caad), 0x156c0e (FUN_00f36c0e), 0xa0621 (FUN_00e80621)
- Direct callers observed (1 total): 0x1de095 (FUN_00fbdfd7)
- Branch census: `{"calls_direct": 9, "calls_indirect": 9, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:43, push:18, call:18, test:6, movss:6, xor:5, je:4, and:3, addss:3, pop:3, lea:2, jmp:2
- SSE/FPU mnemonics: addss, movss
- Stack memory operands: 15
- Image immediates referenced: 0x123c034, 0xf69f4e, 0xf69e05, 0x1097d70, 0xf3cce7, 0xf69e92, 0xf69eb9, 0xf69eb4

## Supported behavioral claims
This body a 119-instruction body over 419 retained bytes with 1 observed direct callers. Mnemonic profile: mov:43, push:18, call:18, test:6, movss:6, xor:5, je:4, and:3. Branch census: {"calls_direct": 9, "calls_indirect": 9, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x2b7d70 (FUN_01097d70), 0x15cce7 (FUN_00f3cce7), 0x1effc2 (FUN_00fcffc2), 0x151e3c (FUN_00f31e3c), 0xa0621 (FUN_00e80621), 0x13caad (FUN_00f1caad). Direct callers (sample): 0x1de095 (FUN_00fbdfd7). SSE/FPU mnemonics: addss, movss. These are static observations from the retained linear decode of 0x189dbc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 119 instructions)
```asm
00f69dbc push ebp
00f69dbd mov ebp esp
00f69dbf and esp 0xfffffff0
00f69dc2 sub esp 0x58
00f69dc5 mov eax dword ptr [0x123c034]
00f69dca xor eax esp
00f69dcc mov dword ptr [esp + 0x54] eax
00f69dd0 push esi
00f69dd1 mov esi ecx
00f69dd3 push edi
00f69dd4 mov eax dword ptr [esi + 0x478]
00f69dda mov dword ptr [esp + 0xc] eax
00f69dde mov eax dword ptr [esi]
00f69de0 call dword ptr [eax + 0x18c]
00f69de6 test eax eax
00f69de8 je 0xf69f4e
00f69dee mov ecx dword ptr [esi + 0x47c]
00f69df4 test ecx ecx
00f69df6 je 0xf69e05
00f69df8 mov eax dword ptr [ecx]
00f69dfa push 1
00f69dfc call dword ptr [eax]
00f69dfe and dword ptr [esi + 0x47c] 0
00f69e05 mov ecx dword ptr [esi + 0x944]
00f69e0b lea eax [esp + 0x10]
00f69e0f push 0
00f69e11 push eax
00f69e12 mov byte ptr [esi + 0x726] 0
00f69e19 call 0x1097d70
00f69e1e movss xmm0 dword ptr [esp + 0x40]
00f69e24 xor ecx ecx
00f69e26 addss xmm0 dword ptr [esp + 0x30]
```

## Acceptance
The per-RVA result in [acceptance-t278.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t278.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-278` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
