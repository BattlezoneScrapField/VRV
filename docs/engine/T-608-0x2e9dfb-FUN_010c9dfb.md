# FUN_010c9dfb (0x2e9dfb)

- Ticket: T-608
- RVA: `0x2e9dfb` / VA: `0x10c9dfb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 371 bytes, decoded 371 bytes, 117 instructions
- Body SHA256: `f8f2f944002635f9c6d8cd0d61edba3a0ead9d01beadc36003b4fd6c4966f115`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-608-0x2e9dfb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2e9dfb.txt`

<!-- procedure-contracts: 0x2e9dfb -->

## Observed static contract
- Direct callees observed: 0x525d9 (FUN_00e325d9), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x2ea0df (FUN_010ca0df), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x2e97ed (FUN_010c9769)
- Branch census: `{"calls_direct": 10, "calls_indirect": 4, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:34, push:23, call:14, lea:11, pop:7, add:4, cmp:4, movss:4, xor:3, je:3, xorps:2, and:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 19
- Image immediates referenced: 0x123c034, 0xe325d9, 0x113336c, 0xe327a6, 0x10c9f3c, 0x10c9f16, 0x1133370, 0xe327a6

## Supported behavioral claims
A 117-instruction body over 371 retained bytes with 1 observed direct caller. Mnemonic profile: mov:34, push:23, call:14, lea:11, pop:7, add:4, cmp:4, movss:4, xor:3, je:3, xorps:2, and:1. Branch census: {"calls_direct": 10, "calls_indirect": 4, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0x525d9 (FUN_00e325d9), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6), 0x527a6 (FUN_00e327a6). Direct callers (sample): 0x2e97ed (FUN_010c9769). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x2e9dfb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 117 instructions)
```asm
010c9dfb push ebx
010c9dfc mov ebx esp
010c9dfe push ecx
010c9dff push ecx
010c9e00 and esp 0xfffffff8
010c9e03 add esp 4
010c9e06 push ebp
010c9e07 mov ebp dword ptr [ebx + 4]
010c9e0a mov dword ptr [esp + 4] ebp
010c9e0e mov ebp esp
010c9e10 sub esp 0x18
010c9e13 mov eax dword ptr [0x123c034]
010c9e18 xor eax ebp
010c9e1a mov dword ptr [ebp - 4] eax
010c9e1d push esi
010c9e1e mov esi dword ptr [0xb6cdf2c]
010c9e24 push edi
010c9e25 mov edi ecx
010c9e27 push edi
010c9e28 mov dword ptr [ebp - 0x14] edi
010c9e2b call 0xe325d9
010c9e30 lea eax [ebp - 8]
010c9e33 mov ecx edi
010c9e35 push eax
010c9e36 call dword ptr [0x113336c]
010c9e3c lea edx [ebp - 9]
010c9e3f mov ecx eax
010c9e41 call 0xe327a6
010c9e46 mov edx dword ptr [esi + 4]
010c9e49 mov edi dword ptr [ebp - 8]
010c9e4c lea eax [edx + edi]
010c9e4f cmp eax 0xea60
```

## Acceptance
The per-RVA result in [acceptance-t608.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t608.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-608` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
