# FUN_00dfebf1 (0x1ebf1)

- Ticket: T-330
- RVA: `0x1ebf1` / VA: `0xdfebf1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 270 bytes, decoded 270 bytes, 91 instructions
- Body SHA256: `408e34b5552e89885491ff1cbab7ea7d64bc14dbd287bf0bb9ca6479ba46050b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1ebf1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ebf1.txt`

<!-- procedure-contracts: 0x1ebf1 -->

## Observed static contract
- Direct callees observed: 0x73a97 (__EH_prolog3_catch_GS), 0xb9f9 (_Fnv1a_append_bytes), 0x1e9d7 (FUN_00dfe9d7), 0x739e4 (FUN_00e539e4), 0x1efa4 (FUN_00dfefa4)
- Direct callers observed (2 total): 0x1f026 (FUN_00dfefa4), 0x16993c (FUN_00f4982c)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 7, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:57, cmp:7, push:6, call:5, je:4, jne:3, jmp:3, and:2, lea:2, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 20
- Image immediates referenced: 0x1119831, 0xe53a97, 0xdeb9f9, 0xdfec43, 0xdfec74, 0xdfec46, 0xdfe9d7, 0xe539e4

## Supported behavioral claims
This body a 91-instruction body over 270 retained bytes with 2 observed direct callers. Mnemonic profile: mov:57, cmp:7, push:6, call:5, je:4, jne:3, jmp:3, and:2. Branch census: {"calls_direct": 5, "jumps_conditional": 7, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x73a97 (__EH_prolog3_catch_GS), 0xb9f9 (_Fnv1a_append_bytes), 0x1e9d7 (FUN_00dfe9d7), 0x739e4 (FUN_00e539e4), 0x1efa4 (FUN_00dfefa4). Direct callers (sample): 0x1f026 (FUN_00dfefa4), 0x16993c (FUN_00f4982c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ebf1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 91 instructions)
```asm
00dfebf1 push 0x1c
00dfebf3 mov eax 0x1119831
00dfebf8 call 0xe53a97
00dfebfd mov dword ptr [ebp - 0x1c] ecx
00dfec00 mov eax dword ptr [ebp + 0xc]
00dfec03 mov esi dword ptr [ebp + 8]
00dfec06 and dword ptr [ebp - 4] 0
00dfec0a push 4
00dfec0c push eax
00dfec0d push 0x811c9dc5
00dfec12 mov dword ptr [ebp - 0x28] ecx
00dfec15 mov dword ptr [ebp - 0x20] esi
00dfec18 mov dword ptr [ebp - 0x18] eax
00dfec1b call 0xdeb9f9
00dfec20 mov edx dword ptr [ebp - 0x1c]
00dfec23 add esp 0xc
00dfec26 mov ebx dword ptr [edx + 0x18]
00dfec29 lea ecx [edx + 4]
00dfec2c mov edi dword ptr [ecx]
00dfec2e and ebx eax
00dfec30 mov eax dword ptr [edx + 0xc]
00dfec33 mov esi dword ptr [eax + ebx*8]
00dfec36 mov dword ptr [ebp - 0x24] esi
00dfec39 cmp esi edi
00dfec3b je 0xdfec43
00dfec3d mov edi dword ptr [eax + ebx*8 + 4]
00dfec41 mov edi dword ptr [edi]
00dfec43 mov esi dword ptr [ebp - 0x20]
00dfec46 cmp edi dword ptr [ebp - 0x24]
00dfec49 je 0xdfec74
00dfec4b mov eax dword ptr [ebp - 0x18]
00dfec4e mov edi dword ptr [edi + 4]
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
