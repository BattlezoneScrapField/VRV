# FUN_00e3bca8 (0x5bca8)

- Ticket: T-333
- RVA: `0x5bca8` / VA: `0xe3bca8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 175 bytes, decoded 175 bytes, 68 instructions
- Body SHA256: `f3def7bc678d78263f167e4e5bc9e12101367a9239a1660d7f91c95959915247`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x5bca8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5bca8.txt`

<!-- procedure-contracts: 0x5bca8 -->

## Observed static contract
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x5bf2e (FUN_00e3bdfe)
- Branch census: `{"calls_direct": 1, "calls_indirect": 3, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:19, push:14, xor:5, call:4, lea:4, test:3, pop:3, sub:2, js:2, add:2, imul:1, div:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0x123c034, 0xe3bd48, 0xe3bcf9, 0x11335dc, 0xe3bd48, 0xe3bd4a, 0xe52e4c

## Supported behavioral claims
This body a 68-instruction body over 175 retained bytes with 1 observed direct callers. Mnemonic profile: mov:19, push:14, xor:5, call:4, lea:4, test:3, pop:3, sub:2. Branch census: {"calls_direct": 1, "calls_indirect": 3, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x72e4c (__security_check_cookie). Direct callers (sample): 0x5bf2e (FUN_00e3bdfe). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5bca8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 68 instructions)
```asm
00e3bca8 push ebp
00e3bca9 mov ebp esp
00e3bcab sub esp 0x28
00e3bcae mov eax dword ptr [0x123c034]
00e3bcb3 xor eax ebp
00e3bcb5 mov dword ptr [ebp - 4] eax
00e3bcb8 push edi
00e3bcb9 mov edi ecx
00e3bcbb push 1
00e3bcbd push dword ptr [0xb6d7a2c]
00e3bcc3 mov eax dword ptr [edi + 4]
00e3bcc6 push eax
00e3bcc7 mov edx dword ptr [eax]
00e3bcc9 call dword ptr [edx + 0x18]
00e3bccc test eax eax
00e3bcce js 0xe3bd48
00e3bcd0 mov eax dword ptr [0xb6e1f44]
00e3bcd5 xor edx edx
00e3bcd7 push esi
00e3bcd8 mov ecx 0x3e8
00e3bcdd lea esi [eax + eax]
00e3bce0 imul eax dword ptr [0xb6e1f3c] 0x190
00e3bcea div ecx
00e3bcec mov ecx eax
00e3bcee cdq
00e3bcef idiv esi
00e3bcf1 test edx edx
00e3bcf3 je 0xe3bcf9
00e3bcf5 sub esi edx
00e3bcf7 add ecx esi
00e3bcf9 push 0x24
00e3bcfb pop esi
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
