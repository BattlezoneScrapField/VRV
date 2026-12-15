# FUN_00f8beec (0x1abeec)

- Ticket: T-425
- RVA: `0x1abeec` / VA: `0xf8beec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 231 bytes, decoded 231 bytes, 73 instructions
- Body SHA256: `f20ef802f2a34fde3220a1c32c5e371a40044d1ca1c01084833b8920db069853`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-425-0x1abeec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1abeec.txt`

<!-- procedure-contracts: 0x1abeec -->

## Observed static contract
- Direct callees observed: 0xa0e21 (FUN_00e80e21), 0x72e5d (FUN_00e52e5d), 0xa82da (FUN_00e882da), 0xa8247 (FUN_00e88247), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (1 total): 0x1ad44b (FUN_00f8d3b2)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:21, push:11, jne:5, call:5, stosd:5, pop:5, cmp:4, xor:3, test:3, je:2, jmp:2, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1123bdd, 0x123c034, 0xf8bfc4, 0xf8bf2d, 0xe80e21, 0xf8bf68, 0xf8bfc4, 0xe52e5d

## Supported behavioral claims
This body a 73-instruction body over 231 retained bytes with 1 observed direct callers. Mnemonic profile: mov:21, push:11, jne:5, call:5, stosd:5, pop:5, cmp:4, xor:3, test:3, je:2, jmp:2, lea:1. Branch census: {"calls_direct": 5, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xa0e21 (FUN_00e80e21), 0x72e5d (FUN_00e52e5d), 0xa82da (FUN_00e882da), 0xa8247 (FUN_00e88247), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x1ad44b (FUN_00f8d3b2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1abeec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 73 instructions)
```asm
00f8beec push ebp
00f8beed mov ebp esp
00f8beef push -1
00f8bef1 push 0x1123bdd
00f8bef6 mov eax dword ptr fs:[0]
00f8befc push eax
00f8befd push esi
00f8befe push edi
00f8beff mov eax dword ptr [0x123c034]
00f8bf04 xor eax ebp
00f8bf06 push eax
00f8bf07 lea eax [ebp - 0xc]
00f8bf0a mov dword ptr fs:[0] eax
00f8bf10 cmp byte ptr [0xb65cb33] 0
00f8bf17 jne 0xf8bfc4
00f8bf1d cmp byte ptr [0xb65cb32] 0
00f8bf24 jne 0xf8bf2d
00f8bf26 add dword ptr [0xb65cb38] 0x64
00f8bf2d push ecx
00f8bf2e call 0xe80e21
00f8bf33 mov esi dword ptr [0xb65caec]
00f8bf39 test esi esi
00f8bf3b jne 0xf8bf68
00f8bf3d cmp byte ptr [0xb65c2df] 0
00f8bf44 je 0xf8bfc4
00f8bf46 push 0x14
00f8bf48 call 0xe52e5d
00f8bf4d mov ecx eax
00f8bf4f sub esp 0x14
00f8bf52 xor eax eax
00f8bf54 mov edi ecx
00f8bf56 stosd dword ptr es:[edi] eax
```

## Acceptance
The per-RVA result in [acceptance-t425.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t425.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-425` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
