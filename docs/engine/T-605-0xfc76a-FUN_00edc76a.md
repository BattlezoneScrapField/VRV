# FUN_00edc76a (0xfc76a)

- Ticket: T-605
- RVA: `0xfc76a` / VA: `0xedc76a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 681 bytes, decoded 681 bytes, 168 instructions
- Body SHA256: `4cd54d3f23b83b3e004f94f2ee33521e76c35b6d3feeb941b7d8f3f6ece65ffe`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xfc76a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfc76a.txt`

<!-- procedure-contracts: 0xfc76a -->

## Observed static contract
- Direct callees observed: 0x32e409 (FUN_0110e409), 0x73ae0 (__alloca_probe_16), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x32dba4 (FUN_0110dba4), 0x32dbba (FUN_0110dbba), 0xfc636 (FUN_00edc636), 0x32c5dc (FUN_0110c5dc)
- Direct callers observed (1 total): 0xf8e2f (FUN_00ed8dfc)
- Branch census: `{"calls_direct": 20, "calls_indirect": 12, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:50, push:35, call:32, pop:8, je:7, add:6, test:6, xor:5, lea:4, cmp:4, and:2, jmp:2
- SSE/FPU mnemonics: none
- Stack memory operands: 15
- Image immediates referenced: 0x123c034, 0x1133174, 0x1133768, 0x110e409, 0xe53ae0, 0x1133850, 0xedc82a, 0x1192778

## Supported behavioral claims
A 168-instruction body over 681 retained bytes with 1 observed direct caller. Mnemonic profile: mov:50, push:35, call:32, pop:8, je:7, add:6, test:6, xor:5, lea:4, cmp:4, and:2, jmp:2. Branch census: {"calls_direct": 20, "calls_indirect": 12, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x32e409 (FUN_0110e409), 0x73ae0 (__alloca_probe_16), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x32dba4 (FUN_0110dba4), 0x32dbba (FUN_0110dbba). Direct callers (sample): 0xf8e2f (FUN_00ed8dfc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfc76a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 168 instructions)
```asm
00edc76a push ebp
00edc76b mov ebp esp
00edc76d sub esp 0x18
00edc770 mov eax dword ptr [0x123c034]
00edc775 xor eax ebp
00edc777 mov dword ptr [ebp - 4] eax
00edc77a mov eax dword ptr [ebp + 8]
00edc77d push ebx
00edc77e push esi
00edc77f push edi
00edc780 mov dword ptr [ebp - 0x18] ecx
00edc783 mov dword ptr [ebp - 0x14] eax
00edc786 call dword ptr [0x1133174]
00edc78c mov esi eax
00edc78e and esi 0xfff8
00edc794 add esi 0x10000
00edc79a push esi
00edc79b push 1
00edc79d call dword ptr [0x1133768]
00edc7a3 pop ecx
00edc7a4 pop ecx
00edc7a5 mov ecx esi
00edc7a7 mov ebx eax
00edc7a9 call 0x110e409
00edc7ae and esi 0xff0
00edc7b4 mov edi eax
00edc7b6 lea eax [esi + 0x1000]
00edc7bc call 0xe53ae0
00edc7c1 push 0
00edc7c3 lea eax [ebp - 8]
00edc7c6 push 0
00edc7c8 push eax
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
