# FUN_00f1a3ff (0x13a3ff)

- Ticket: T-606
- RVA: `0x13a3ff` / VA: `0xf1a3ff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 709 bytes, decoded 709 bytes, 164 instructions
- Body SHA256: `ed391175cf65cfbe0850e5f74150880c74c037a2554f59871b0a9f3bfe11ecde`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x13a3ff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x13a3ff.txt`

<!-- procedure-contracts: 0x13a3ff -->

## Observed static contract
- Direct callees observed: 0x2714ca (FUN_010514ca), 0x3365b0 (FUN_011165b0), 0x217b9b (FUN_00ff7b9b), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (3 total): 0xb783e (FUN_00e97774), 0xb7ce5 (FUN_00e97bd5), 0x13a396 (FUN_00f1a366)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:38, push:25, movaps:20, cvtss2sd:16, movsd:16, shufps:12, call:7, add:7, movups:4, pop:4, xorps:4, test:3
- SSE/FPU mnemonics: movsd
- Stack memory operands: 34
- Image immediates referenced: 0xf1a6bc, 0xf1a6bc, 0x10514ca, 0x11165b0, 0xf1a6bc, 0x11883d0, 0xff7b9b, 0x119c658

## Supported behavioral claims
A 164-instruction body over 709 retained bytes with 3 observed direct callers. Mnemonic profile: mov:38, push:25, movaps:20, cvtss2sd:16, movsd:16, shufps:12, call:7, add:7, movups:4, pop:4, xorps:4, test:3. Branch census: {"calls_direct": 7, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x2714ca (FUN_010514ca), 0x3365b0 (FUN_011165b0), 0x217b9b (FUN_00ff7b9b), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0xb783e (FUN_00e97774), 0xb7ce5 (FUN_00e97bd5), 0x13a396 (FUN_00f1a366). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x13a3ff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 164 instructions)
```asm
00f1a3ff push ebp
00f1a400 mov ebp esp
00f1a402 and esp 0xfffffff0
00f1a405 sub esp 0x58
00f1a408 mov eax dword ptr [ebp + 0xc]
00f1a40b push esi
00f1a40c mov dword ptr [esp + 0x18] eax
00f1a410 mov eax dword ptr [ebp + 0x10]
00f1a413 push edi
00f1a414 mov edi ecx
00f1a416 mov dword ptr [esp + 0x18] eax
00f1a41a mov eax dword ptr [ebp + 0x14]
00f1a41d mov ecx dword ptr [ebp + 8]
00f1a420 mov dword ptr [esp + 0x14] eax
00f1a424 mov eax dword ptr [edi + 0x934]
00f1a42a test eax eax
00f1a42c je 0xf1a6bc
00f1a432 mov edx dword ptr [eax + 0x19c]
00f1a438 test edx edx
00f1a43a je 0xf1a6bc
00f1a440 push ecx
00f1a441 push dword ptr [esp + 0x18]
00f1a445 lea esi [edi + 0x960]
00f1a44b push dword ptr [esp + 0x20]
00f1a44f push dword ptr [esp + 0x28]
00f1a453 push ecx
00f1a454 mov ecx esi
00f1a456 call 0x10514ca
00f1a45b movups xmm0 xmmword ptr [esi]
00f1a45e add esp 0x14
00f1a461 movaps xmmword ptr [esp + 0x20] xmm0
00f1a466 mov ecx esi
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
