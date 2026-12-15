# FUN_00dfd6fd (0x1d6fd)

- Ticket: T-330
- RVA: `0x1d6fd` / VA: `0xdfd6fd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 241 bytes, decoded 241 bytes, 82 instructions
- Body SHA256: `993da7f50f17ac9370cedd178df09591cba265d3a076e1dce67e6cea924e0148`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1d6fd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d6fd.txt`

<!-- procedure-contracts: 0x1d6fd -->

## Observed static contract
- Direct callees observed: 0x73a97 (__EH_prolog3_catch_GS), 0xb9f9 (_Fnv1a_append_bytes), 0x19a98 (FUN_00df9a98), 0x739e4 (FUN_00e539e4), 0x1729d (FUN_00df729d), 0x1d812 (FUN_00dfd812)
- Direct callers observed (2 total): 0x1d648 (FUN_00dfd61f), 0x1573d1 (FUN_00f372eb)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 7, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:44, push:9, cmp:7, call:6, je:4, jne:3, jmp:3, and:2, lea:2, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 20
- Image immediates referenced: 0x1119725, 0xe53a97, 0xdeb9f9, 0xdfd74f, 0xdfd780, 0xdfd752, 0xdf9a98, 0xe539e4

## Supported behavioral claims
This body a 82-instruction body over 241 retained bytes with 2 observed direct callers. Mnemonic profile: mov:44, push:9, cmp:7, call:6, je:4, jne:3, jmp:3, and:2. Branch census: {"calls_direct": 6, "jumps_conditional": 7, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x73a97 (__EH_prolog3_catch_GS), 0xb9f9 (_Fnv1a_append_bytes), 0x19a98 (FUN_00df9a98), 0x739e4 (FUN_00e539e4), 0x1729d (FUN_00df729d), 0x1d812 (FUN_00dfd812). Direct callers (sample): 0x1d648 (FUN_00dfd61f), 0x1573d1 (FUN_00f372eb). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d6fd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 82 instructions)
```asm
00dfd6fd push 0x1c
00dfd6ff mov eax 0x1119725
00dfd704 call 0xe53a97
00dfd709 mov dword ptr [ebp - 0x1c] ecx
00dfd70c mov eax dword ptr [ebp + 0xc]
00dfd70f mov esi dword ptr [ebp + 8]
00dfd712 and dword ptr [ebp - 4] 0
00dfd716 push 4
00dfd718 push eax
00dfd719 push 0x811c9dc5
00dfd71e mov dword ptr [ebp - 0x28] ecx
00dfd721 mov dword ptr [ebp - 0x20] esi
00dfd724 mov dword ptr [ebp - 0x18] eax
00dfd727 call 0xdeb9f9
00dfd72c mov edx dword ptr [ebp - 0x1c]
00dfd72f add esp 0xc
00dfd732 mov ebx dword ptr [edx + 0x18]
00dfd735 lea ecx [edx + 4]
00dfd738 mov edi dword ptr [ecx]
00dfd73a and ebx eax
00dfd73c mov eax dword ptr [edx + 0xc]
00dfd73f mov esi dword ptr [eax + ebx*8]
00dfd742 mov dword ptr [ebp - 0x24] esi
00dfd745 cmp esi edi
00dfd747 je 0xdfd74f
00dfd749 mov edi dword ptr [eax + ebx*8 + 4]
00dfd74d mov edi dword ptr [edi]
00dfd74f mov esi dword ptr [ebp - 0x20]
00dfd752 cmp edi dword ptr [ebp - 0x24]
00dfd755 je 0xdfd780
00dfd757 mov eax dword ptr [ebp - 0x18]
00dfd75a mov edi dword ptr [edi + 4]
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
