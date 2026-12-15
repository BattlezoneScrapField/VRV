# FUN_0108a6ca (0x2aa6ca)

- Ticket: T-331
- RVA: `0x2aa6ca` / VA: `0x108a6ca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 275 bytes, decoded 275 bytes, 92 instructions
- Body SHA256: `7029b3c3ba233e6dca8083da008c7786b0bb629379355c617ab7891c9e933e99`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x2aa6ca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2aa6ca.txt`

<!-- procedure-contracts: 0x2aa6ca -->

## Observed static contract
- Direct callees observed: 0x10218 (IsUndefined), 0x2a6fcf (FUN_01086fcf), 0x10278 (AddressOrGUID), 0x2a6a44 (FUN_01086a44), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 5, "calls_indirect": 5, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:22, push:21, call:10, test:5, cmp:5, lea:5, je:4, jne:4, pop:4, xor:3, sub:2, jmp:2
- SSE/FPU mnemonics: none
- Stack memory operands: 18
- Image immediates referenced: 0x123c034, 0x108a7c6, 0x108a7c6, 0x108a7c6, 0x108a7c6, 0x108a725, 0xdf0218, 0x108a7c6

## Supported behavioral claims
This body a 92-instruction body over 275 retained bytes with 0 observed direct callers. Mnemonic profile: mov:22, push:21, call:10, test:5, cmp:5, lea:5, je:4, jne:4. Branch census: {"calls_direct": 5, "calls_indirect": 5, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x10218 (IsUndefined), 0x2a6fcf (FUN_01086fcf), 0x10278 (AddressOrGUID), 0x2a6a44 (FUN_01086a44), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2aa6ca; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 92 instructions)
```asm
0108a6ca sub esp 0xc
0108a6cd mov eax dword ptr [0x123c034]
0108a6d2 xor eax esp
0108a6d4 mov dword ptr [esp + 8] eax
0108a6d8 push ebx
0108a6d9 push ebp
0108a6da mov ebp dword ptr [esp + 0x18]
0108a6de push esi
0108a6df push edi
0108a6e0 mov edi ecx
0108a6e2 test ebp ebp
0108a6e4 je 0x108a7c6
0108a6ea mov esi dword ptr [esp + 0x24]
0108a6ee test esi esi
0108a6f0 js 0x108a7c6
0108a6f6 cmp dword ptr [edi + 0x22c] 0
0108a6fd je 0x108a7c6
0108a703 cmp byte ptr [edi + 8] 1
0108a707 je 0x108a7c6
0108a70d cmp byte ptr [esp + 0x5c] 0
0108a712 jne 0x108a725
0108a714 lea ecx [esp + 0x34]
0108a718 call 0xdf0218
0108a71d test al al
0108a71f jne 0x108a7c6
0108a725 mov ebx dword ptr [esp + 0x60]
0108a729 test ebx ebx
0108a72b jne 0x108a736
0108a72d mov eax dword ptr [edi]
0108a72f mov ecx edi
0108a731 call dword ptr [eax + 0x48]
0108a734 mov ebx eax
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
