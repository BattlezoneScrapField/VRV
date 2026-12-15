# FUN_00f8bbcc (0x1abbcc)

- Ticket: T-465
- RVA: `0x1abbcc` / VA: `0xf8bbcc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 88 bytes, decoded 88 bytes, 24 instructions
- Body SHA256: `7ed0c6d69cde91383e5d87dc62b2cc5565d74c2d5f38dff23aa1e24fb6296aba`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-465-0x1abbcc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1abbcc.txt`

<!-- procedure-contracts: 0x1abbcc -->

## Observed static contract
- Direct callees observed: 0x155596 (FUN_00f35596)
- Direct callers observed (1 total): 0x1ac5c0 (FUN_00f8c579)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:7, push:6, cmp:2, xor:1, lea:1, jne:1, je:1, call:1, and:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1123bc2, 0x123c034, 0xf8bc17, 0xf8bc17, 0xf35596

## Supported behavioral claims
This body a 24-instruction body over 88 retained bytes with 1 observed direct callers. Mnemonic profile: mov:7, push:6, cmp:2, xor:1, lea:1, jne:1, je:1, call:1, and:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x155596 (FUN_00f35596). Direct callers (sample): 0x1ac5c0 (FUN_00f8c579). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1abbcc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00f8bbcc push ebp
00f8bbcd mov ebp esp
00f8bbcf push -1
00f8bbd1 push 0x1123bc2
00f8bbd6 mov eax dword ptr fs:[0]
00f8bbdc push eax
00f8bbdd mov eax dword ptr [0x123c034]
00f8bbe2 xor eax ebp
00f8bbe4 push eax
00f8bbe5 lea eax [ebp - 0xc]
00f8bbe8 mov dword ptr fs:[0] eax
00f8bbee cmp byte ptr [0xb65cb33] 0
00f8bbf5 jne 0xf8bc17
00f8bbf7 cmp byte ptr [0xb65cb40] 0
00f8bbfe je 0xf8bc17
00f8bc00 mov ecx dword ptr [0xb65cb3c]
00f8bc06 push 0xb65cb40
00f8bc0b call 0xf35596
00f8bc10 and dword ptr [0xb65cbc0] 0
00f8bc17 mov ecx dword ptr [ebp - 0xc]
00f8bc1a mov dword ptr fs:[0] ecx
00f8bc21 pop ecx
00f8bc22 leave
00f8bc23 ret
```

## Acceptance
The per-RVA result in [acceptance-t465.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t465.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-465` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
