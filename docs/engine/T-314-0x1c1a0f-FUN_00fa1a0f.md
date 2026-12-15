# FUN_00fa1a0f (0x1c1a0f)

- Ticket: T-314
- RVA: `0x1c1a0f` / VA: `0xfa1a0f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 129 bytes, decoded 129 bytes, 52 instructions
- Body SHA256: `8f85566cd2d599d146693b63d85269417f2f165f9c5ec18cd7b94288591dca01`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-314-0x1c1a0f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c1a0f.txt`

<!-- procedure-contracts: 0x1c1a0f -->

## Observed static contract
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x1c1b8f (FUN_00fa1b55)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:12, push:7, xor:3, cmp:3, je:3, test:3, pop:3, sub:2, call:2, add:2, jle:2, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x123c034, 0xfa1a83, 0xfa1a82, 0xfa1a81, 0xfa1a76, 0xfa1a69, 0xfa1a5c, 0xfa1a76

## Supported behavioral claims
This body a 52-instruction body over 129 retained bytes with 1 observed direct callers. Mnemonic profile: mov:12, push:7, xor:3, cmp:3, je:3, test:3, pop:3, sub:2. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1c1b8f (FUN_00fa1b55). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c1a0f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 52 instructions)
```asm
00fa1a0f push ebp
00fa1a10 mov ebp esp
00fa1a12 sub esp 0x44
00fa1a15 mov eax dword ptr [0x123c034]
00fa1a1a xor eax ebp
00fa1a1c mov dword ptr [ebp - 4] eax
00fa1a1f push esi
00fa1a20 mov esi ecx
00fa1a22 and dword ptr [esi + 0x20] 0
00fa1a26 cmp byte ptr [esi + 0x2a] 0
00fa1a2a je 0xfa1a83
00fa1a2c mov eax dword ptr [esi + 0x1c]
00fa1a2f lea ecx [ebp - 0x44]
00fa1a32 push ebx
00fa1a33 push 0x10
00fa1a35 push ecx
00fa1a36 push eax
00fa1a37 call dword ptr [eax + 0x48]
00fa1a3a mov ebx eax
00fa1a3c add esp 0xc
00fa1a3f test ebx ebx
00fa1a41 je 0xfa1a82
00fa1a43 push edi
00fa1a44 mov edi dword ptr [0x129aa58]
00fa1a4a test edi edi
00fa1a4c jle 0xfa1a81
00fa1a4e mov edx dword ptr [0x129aa54]
00fa1a54 mov ecx dword ptr [edx]
00fa1a56 xor eax eax
00fa1a58 test ebx ebx
00fa1a5a jle 0xfa1a76
00fa1a5c cmp dword ptr [ebp + eax*4 - 0x44] ecx
```

## Acceptance
The per-RVA result in [acceptance-t314.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t314.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-314` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
