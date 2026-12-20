# DamageF (0xd7201)

- Ticket: T-605
- RVA: `0xd7201` / VA: `0xeb7201`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 90 bytes, decoded 90 bytes, 30 instructions
- Body SHA256: `f69861d598445d07d0a44a255bf8ebb2c72cfa0b76e7ea9559be325b92b4170c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd7201.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd7201.txt`

<!-- procedure-contracts: 0xd7201 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:11, xor:3, call:3, and:3, push:2, movss:2, sub:1, test:1, je:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 13
- Image immediates referenced: 0x123c034, 0xdeb37d, 0xeb724f, 0xe52e4c

## Supported behavioral claims
A 30-instruction body over 90 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, xor:3, call:3, and:3, push:2, movss:2, sub:1, test:1, je:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd7201; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00eb7201 push ebp
00eb7202 mov ebp esp
00eb7204 sub esp 0x24
00eb7207 mov eax dword ptr [0x123c034]
00eb720c xor eax ebp
00eb720e mov dword ptr [ebp - 4] eax
00eb7211 mov ecx dword ptr [ebp + 8]
00eb7214 call 0xdeb37d
00eb7219 mov ecx eax
00eb721b test ecx ecx
00eb721d je 0xeb724f
00eb721f movss xmm0 dword ptr [ebp + 0xc]
00eb7224 lea edx [ebp - 0x24]
00eb7227 and dword ptr [ebp - 0x1c] 0
00eb722b xor eax eax
00eb722d and dword ptr [ebp - 0x18] 0
00eb7231 and dword ptr [ebp - 0x14] 0
00eb7235 mov dword ptr [ebp - 0xc] eax
00eb7238 mov byte ptr [ebp - 8] al
00eb723b mov dword ptr [ebp - 0x24] eax
00eb723e mov dword ptr [ebp - 0x20] eax
00eb7241 movss dword ptr [ebp - 0x10] xmm0
00eb7246 mov eax dword ptr [ecx]
00eb7248 push edx
00eb7249 call dword ptr [eax + 0xb0]
00eb724f mov ecx dword ptr [ebp - 4]
00eb7252 xor ecx ebp
00eb7254 call 0xe52e4c
00eb7259 leave
00eb725a ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
