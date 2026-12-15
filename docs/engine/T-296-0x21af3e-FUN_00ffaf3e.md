# FUN_00ffaf3e (0x21af3e)

- Ticket: T-296
- RVA: `0x21af3e` / VA: `0xffaf3e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 197 bytes, decoded 197 bytes, 50 instructions
- Body SHA256: `033e440c25f0a005d63f06fd90c0e178c25149eef1aca354659a1fb663df4917`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-296-0x21af3e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21af3e.txt`

<!-- procedure-contracts: 0x21af3e -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x3811d (FUN_00e1811d), 0x10a9e (FUN_00df0a9e), 0x2b6bc0 (FUN_01096bc0), 0x2b6bc0 (FUN_01096bc0), 0x2b6f50 (FUN_01096f50), 0x739be (__EH_epilog3)
- Direct callers observed (13 total): 0x1a8f8 (FUN_00dfa8bf), 0x1fc6e (FUN_00dffc56), 0x21117 (FUN_00e01105), 0x2161b (FUN_00e015cd), 0x21667 (FUN_00e015cd), 0x16db97 (FUN_00f4d992), 0x18bec9 (FUN_00f6baf5), 0x211b28 (FUN_00ff1b18)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:23, call:7, push:4, test:4, je:4, and:2, cmp:2, jne:2, ret:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x11277e8, 0xe539f5, 0xe1811d, 0x119e008, 0xdf0a9e, 0xffafd8, 0xffafe4, 0xffafb3

## Supported behavioral claims
This body a 50-instruction body over 197 retained bytes with 13 observed direct callers. Mnemonic profile: mov:23, call:7, push:4, test:4, je:4, and:2, cmp:2, jne:2. Branch census: {"calls_direct": 7, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x3811d (FUN_00e1811d), 0x10a9e (FUN_00df0a9e), 0x2b6bc0 (FUN_01096bc0), 0x2b6bc0 (FUN_01096bc0), 0x2b6f50 (FUN_01096f50). Direct callers (sample): 0x1a8f8 (FUN_00dfa8bf), 0x1fc6e (FUN_00dffc56), 0x21117 (FUN_00e01105), 0x2161b (FUN_00e015cd), 0x21667 (FUN_00e015cd), 0x16db97 (FUN_00f4d992). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21af3e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 50 instructions)
```asm
00ffaf3e push 4
00ffaf40 mov eax 0x11277e8
00ffaf45 call 0xe539f5
00ffaf4a mov esi ecx
00ffaf4c mov dword ptr [ebp - 0x10] esi
00ffaf4f call 0xe1811d
00ffaf54 and dword ptr [ebp - 4] 0
00ffaf58 mov ecx esi
00ffaf5a push dword ptr [ebp + 8]
00ffaf5d mov dword ptr [esi] 0x119e008
00ffaf63 call 0xdf0a9e
00ffaf68 mov edx dword ptr [ebp + 0xc]
00ffaf6b test edx edx
00ffaf6d je 0xffafd8
00ffaf6f mov dword ptr [esi + 0xf4] edx
00ffaf75 mov eax dword ptr [edx + 0xf8]
00ffaf7b mov dword ptr [esi + 0xf8] eax
00ffaf81 mov eax dword ptr [edx + 0xf0]
00ffaf87 mov dword ptr [esi + 0xf0] eax
00ffaf8d mov ecx dword ptr [eax + 0xf4]
00ffaf93 cmp ecx edx
00ffaf95 jne 0xffafe4
00ffaf97 mov edi 0x100
00ffaf9c mov dword ptr [eax + 0xf4] esi
00ffafa2 test dword ptr [eax + 0xfc] edi
00ffafa8 je 0xffafb3
00ffafaa mov ecx eax
00ffafac push 1
00ffafae call 0x1096bc0
00ffafb3 and dword ptr [edx + 0xf8] 0
00ffafba test dword ptr [edx + 0xfc] edi
00ffafc0 je 0xffafcb
```

## Acceptance
The per-RVA result in [acceptance-t296.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t296.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-296` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
