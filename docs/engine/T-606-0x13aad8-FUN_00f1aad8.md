# FUN_00f1aad8 (0x13aad8)

- Ticket: T-606
- RVA: `0x13aad8` / VA: `0xf1aad8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1779 bytes, decoded 1779 bytes, 393 instructions
- Body SHA256: `adca5a5408d611ec7a96e35188e20ca8a77890db81fd54e7fc51bd59c5ef49d8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x13aad8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x13aad8.txt`

<!-- procedure-contracts: 0x13aad8 -->

## Observed static contract
- Direct callees observed: 0x21e843 (FUN_00ffe843), 0x21e7a7 (FUN_00ffe7a7), 0x21e843 (FUN_00ffe843), 0x3365b0 (FUN_011165b0), 0x217b9b (FUN_00ff7b9b), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (4 total): 0xb6b3f (FUN_00e96a97), 0x1392a6 (FUN_00f1920c), 0x13a35b (FUN_00f1a24c), 0x1a4762 (FUN_00f84648)
- Branch census: `{"calls_direct": 19, "jumps_conditional": 13, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:85, push:47, movaps:45, cvtss2sd:32, movsd:32, movups:28, shufps:24, call:19, add:14, lea:11, xorps:9, test:8
- SSE/FPU mnemonics: addss, comiss, minss, movsd, movss
- Stack memory operands: 80
- Image immediates referenced: 0x123c034, 0xf1ab1e, 0xf1b1b5, 0xf1abde, 0xf1abde, 0xffe843, 0xf1ab72, 0xf1ab89

## Supported behavioral claims
A 393-instruction body over 1779 retained bytes with 4 observed direct callers. Mnemonic profile: mov:85, push:47, movaps:45, cvtss2sd:32, movsd:32, movups:28, shufps:24, call:19, add:14, lea:11, xorps:9, test:8. Branch census: {"calls_direct": 19, "jumps_conditional": 13, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x21e843 (FUN_00ffe843), 0x21e7a7 (FUN_00ffe7a7), 0x21e843 (FUN_00ffe843), 0x3365b0 (FUN_011165b0), 0x217b9b (FUN_00ff7b9b), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0xb6b3f (FUN_00e96a97), 0x1392a6 (FUN_00f1920c), 0x13a35b (FUN_00f1a24c), 0x1a4762 (FUN_00f84648). SSE/FPU mnemonics: addss, comiss, minss, movsd, movss. These are static observations from the retained linear decode of 0x13aad8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 393 instructions)
```asm
00f1aad8 push ebp
00f1aad9 mov ebp esp
00f1aadb and esp 0xfffffff0
00f1aade sub esp 0xa8
00f1aae4 mov eax dword ptr [0x123c034]
00f1aae9 xor eax esp
00f1aaeb mov dword ptr [esp + 0xa4] eax
00f1aaf2 mov edx dword ptr [ebp + 0xc]
00f1aaf5 push esi
00f1aaf6 push edi
00f1aaf7 mov edi ecx
00f1aaf9 mov ecx dword ptr [ebp + 8]
00f1aafc mov dword ptr [esp + 0xa4] ecx
00f1ab03 mov eax dword ptr [edi + 0x934]
00f1ab09 test eax eax
00f1ab0b jne 0xf1ab1e
00f1ab0d mov eax dword ptr [ebp + 0x10]
00f1ab10 test eax eax
00f1ab12 je 0xf1b1b5
00f1ab18 mov dword ptr [edi + 0x934] eax
00f1ab1e cmp byte ptr [ebp + 0x14] 0
00f1ab22 je 0xf1abde
00f1ab28 cmp byte ptr [ebp + 0x18] 0
00f1ab2c jne 0xf1abde
00f1ab32 push edx
00f1ab33 mov edx ecx
00f1ab35 lea ecx [esp + 0x64]
00f1ab39 call 0xffe843
00f1ab3e lea esi [edi + 0x960]
00f1ab44 pop ecx
00f1ab45 movups xmm0 xmmword ptr [eax]
00f1ab48 movups xmmword ptr [esi] xmm0
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
