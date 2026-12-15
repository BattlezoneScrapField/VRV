# FUN_0108d1ee (0x2ad1ee)

- Ticket: T-336
- RVA: `0x2ad1ee` / VA: `0x108d1ee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 120 bytes, decoded 120 bytes, 47 instructions
- Body SHA256: `40d1059cc8b8823767080167bbff2e96b7769b7fd9ea42fd0c00c7310c178828`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2ad1ee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2ad1ee.txt`

<!-- procedure-contracts: 0x2ad1ee -->

## Observed static contract
- Direct callees observed: 0x2b10dd (FUN_010910dd), 0x4b0e1 (FUN_00e2b0e1), 0x4b0e1 (FUN_00e2b0e1)
- Direct callers observed (2 total): 0x2afbf0 (FUN_0108f8f5), 0x2afe55 (FUN_0108f8f5)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:17, push:6, cmp:3, call:3, sub:3, add:2, jmp:2, pop:2, je:1, test:1, jne:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x108d25f, 0x10910dd, 0x108d25f, 0xffffff, 0x108d231, 0x108d239, 0x108d25f, 0xe2b0e1

## Supported behavioral claims
This body a 47-instruction body over 120 retained bytes with 2 observed direct callers. Mnemonic profile: mov:17, push:6, cmp:3, call:3, sub:3, add:2, jmp:2, pop:2. Branch census: {"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x2b10dd (FUN_010910dd), 0x4b0e1 (FUN_00e2b0e1), 0x4b0e1 (FUN_00e2b0e1). Direct callers (sample): 0x2afbf0 (FUN_0108f8f5), 0x2afe55 (FUN_0108f8f5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2ad1ee; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 47 instructions)
```asm
0108d1ee push esi
0108d1ef push edi
0108d1f0 mov edi ecx
0108d1f2 mov eax dword ptr [edi + 0x24]
0108d1f5 cmp eax dword ptr [edi + 0x28]
0108d1f8 je 0x108d25f
0108d1fa mov eax dword ptr [edi + 0x50]
0108d1fd push ecx
0108d1fe mov edx esp
0108d200 push ecx
0108d201 mov ecx esp
0108d203 mov dword ptr [edx] eax
0108d205 mov eax dword ptr [esp + 0x14]
0108d209 mov dword ptr [ecx] eax
0108d20b call 0x10910dd
0108d210 add esp 8
0108d213 test al al
0108d215 jne 0x108d25f
0108d217 mov esi dword ptr [esp + 0xc]
0108d21b sub esi dword ptr [edi + 0x50]
0108d21e mov ecx dword ptr [edi + 0x28]
0108d221 and esi 0xffffff
0108d227 cmp dword ptr [edi + 0x24] ecx
0108d22a ja 0x108d231
0108d22c sub ecx dword ptr [edi + 0x24]
0108d22f jmp 0x108d239
0108d231 mov eax dword ptr [edi + 0x2c]
0108d234 sub eax dword ptr [edi + 0x24]
0108d237 add ecx eax
0108d239 cmp esi ecx
0108d23b jae 0x108d25f
0108d23d lea ecx [edi + 0x20]
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
