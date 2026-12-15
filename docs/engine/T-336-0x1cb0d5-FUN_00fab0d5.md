# FUN_00fab0d5 (0x1cb0d5)

- Ticket: T-336
- RVA: `0x1cb0d5` / VA: `0xfab0d5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 347 bytes, decoded 347 bytes, 111 instructions
- Body SHA256: `fb0b0939f0053751c127fae75d7ee2095bffbedf352b5be206af3f46ef8862ad`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1cb0d5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cb0d5.txt`

<!-- procedure-contracts: 0x1cb0d5 -->

## Observed static contract
- Direct callees observed: 0x33337c (FUN_0111337c), 0x33337c (FUN_0111337c), 0x33337c (FUN_0111337c), 0x33337c (FUN_0111337c), 0x33337c (FUN_0111337c), 0x1d356b (FUN_00fb356b), 0x33337c (FUN_0111337c), 0x33337c (FUN_0111337c)
- Direct callers observed (4 total): 0x1c92fe (FUN_00fa8c86), 0x1c9463 (FUN_00fa8c86), 0x1ca9c3 (FUN_00faa792), 0x1caa36 (FUN_00faa792)
- Branch census: `{"calls_direct": 17, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:22, push:19, pop:19, call:17, xor:15, cmp:5, jne:3, inc:3, je:2, jmp:2, test:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfab159, 0x111337c, 0x111337c, 0x111337c, 0x111337c, 0xfab141, 0xfab152, 0x111337c

## Supported behavioral claims
This body a 111-instruction body over 347 retained bytes with 4 observed direct callers. Mnemonic profile: mov:22, push:19, pop:19, call:17, xor:15, cmp:5, jne:3, inc:3. Branch census: {"calls_direct": 17, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x33337c (FUN_0111337c), 0x33337c (FUN_0111337c), 0x33337c (FUN_0111337c), 0x33337c (FUN_0111337c), 0x33337c (FUN_0111337c), 0x1d356b (FUN_00fb356b). Direct callers (sample): 0x1c92fe (FUN_00fa8c86), 0x1c9463 (FUN_00fa8c86), 0x1ca9c3 (FUN_00faa792), 0x1caa36 (FUN_00faa792). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cb0d5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 111 instructions)
```asm
00fab0d5 push ecx
00fab0d6 cmp dword ptr [0x129b324] 1
00fab0dd push ebx
00fab0de mov bl byte ptr [0x129a9f8]
00fab0e4 push esi
00fab0e5 mov byte ptr [0x129a9f8] 1
00fab0ec jne 0xfab159
00fab0ee mov ecx dword ptr [0x129b974]
00fab0f4 xor edx edx
00fab0f6 push 0xf423f
00fab0fb call 0x111337c
00fab100 pop ecx
00fab101 mov ecx dword ptr [0x129b934]
00fab107 xor edx edx
00fab109 push 0x3f
00fab10b call 0x111337c
00fab110 pop ecx
00fab111 mov ecx dword ptr [0x129b978]
00fab117 xor edx edx
00fab119 push 0x64
00fab11b inc edx
00fab11c call 0x111337c
00fab121 pop ecx
00fab122 mov ecx dword ptr [0x129b97c]
00fab128 xor edx edx
00fab12a push 8
00fab12c call 0x111337c
00fab131 mov eax dword ptr [0x129b32c]
00fab136 pop ecx
00fab137 cmp eax 5
00fab13a je 0xfab141
00fab13c cmp eax 6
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
