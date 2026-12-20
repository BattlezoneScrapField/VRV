# SelfDamage (0xd725b)

- Ticket: T-605
- RVA: `0xd725b` / VA: `0xeb725b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 97 bytes, decoded 97 bytes, 32 instructions
- Body SHA256: `19bef6986d4450380a1c2f717915d06ac596555699bfe862c5fc4a1092197d97`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd725b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd725b.txt`

<!-- procedure-contracts: 0xd725b -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:12, push:3, call:3, and:3, xor:2, movss:2, sub:1, test:1, je:1, lea:1, pop:1, leave:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 13
- Image immediates referenced: 0x123c034, 0xdeb37d, 0xeb72af, 0xe52e4c

## Supported behavioral claims
A 32-instruction body over 97 retained bytes with 0 observed direct callers. Mnemonic profile: mov:12, push:3, call:3, and:3, xor:2, movss:2, sub:1, test:1, je:1, lea:1, pop:1, leave:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd725b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00eb725b push ebp
00eb725c mov ebp esp
00eb725e sub esp 0x24
00eb7261 mov eax dword ptr [0x123c034]
00eb7266 xor eax ebp
00eb7268 mov dword ptr [ebp - 4] eax
00eb726b push esi
00eb726c mov esi dword ptr [ebp + 8]
00eb726f mov ecx esi
00eb7271 call 0xdeb37d
00eb7276 mov ecx eax
00eb7278 test ecx ecx
00eb727a je 0xeb72af
00eb727c movss xmm0 dword ptr [ebp + 0xc]
00eb7281 lea edx [ebp - 0x24]
00eb7284 and dword ptr [ebp - 0x1c] 0
00eb7288 and dword ptr [ebp - 0x18] 0
00eb728c and dword ptr [ebp - 0x14] 0
00eb7290 mov dword ptr [ebp - 0xb] 0x10000
00eb7297 movss dword ptr [ebp - 0x10] xmm0
00eb729c mov dword ptr [ebp - 0x24] esi
00eb729f mov dword ptr [ebp - 0x20] esi
00eb72a2 mov byte ptr [ebp - 0xc] 1
00eb72a6 mov eax dword ptr [ecx]
00eb72a8 push edx
00eb72a9 call dword ptr [eax + 0xb0]
00eb72af mov ecx dword ptr [ebp - 4]
00eb72b2 xor ecx ebp
00eb72b4 pop esi
00eb72b5 call 0xe52e4c
00eb72ba leave
00eb72bb ret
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
