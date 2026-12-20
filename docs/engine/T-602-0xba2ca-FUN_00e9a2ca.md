# FUN_00e9a2ca (0xba2ca)

- Ticket: T-602
- RVA: `0xba2ca` / VA: `0xe9a2ca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 709 bytes, decoded 709 bytes, 164 instructions
- Body SHA256: `37a5d37dedeb7ccf0db11b7e7bcc55cdaeb99eeaa3894df9da82d80fbfb9a2cc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xba2ca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xba2ca.txt`

<!-- procedure-contracts: 0xba2ca -->

## Observed static contract
- Direct callees observed: 0x2714ca (FUN_010514ca), 0x3365b0 (FUN_011165b0), 0x217b9b (FUN_00ff7b9b), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (3 total): 0xba261 (FUN_00e9a231), 0xbd00e (FUN_00e9cf44), 0xbd4b5 (FUN_00e9d3a5)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:38, push:25, movaps:20, cvtss2sd:16, movsd:16, shufps:12, call:7, add:7, movups:4, pop:4, xorps:4, test:3
- SSE/FPU mnemonics: movsd
- Stack memory operands: 34
- Image immediates referenced: 0xe9a587, 0xe9a587, 0x10514ca, 0x11165b0, 0xe9a587, 0x11883d0, 0xff7b9b, 0x118839c

## Supported behavioral claims
A 164-instruction body over 709 retained bytes with 3 observed direct callers. Mnemonic profile: mov:38, push:25, movaps:20, cvtss2sd:16, movsd:16, shufps:12, call:7, add:7, movups:4, pop:4, xorps:4, test:3. Branch census: {"calls_direct": 7, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x2714ca (FUN_010514ca), 0x3365b0 (FUN_011165b0), 0x217b9b (FUN_00ff7b9b), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0xba261 (FUN_00e9a231), 0xbd00e (FUN_00e9cf44), 0xbd4b5 (FUN_00e9d3a5). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0xba2ca; no runtime behavior is claimed.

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
00e9a2ca push ebp
00e9a2cb mov ebp esp
00e9a2cd and esp 0xfffffff0
00e9a2d0 sub esp 0x58
00e9a2d3 mov eax dword ptr [ebp + 0xc]
00e9a2d6 push esi
00e9a2d7 mov dword ptr [esp + 0x18] eax
00e9a2db mov eax dword ptr [ebp + 0x10]
00e9a2de push edi
00e9a2df mov edi ecx
00e9a2e1 mov dword ptr [esp + 0x18] eax
00e9a2e5 mov eax dword ptr [ebp + 0x14]
00e9a2e8 mov ecx dword ptr [ebp + 8]
00e9a2eb mov dword ptr [esp + 0x14] eax
00e9a2ef mov eax dword ptr [edi + 0xa04]
00e9a2f5 test eax eax
00e9a2f7 je 0xe9a587
00e9a2fd mov edx dword ptr [eax + 0x19c]
00e9a303 test edx edx
00e9a305 je 0xe9a587
00e9a30b push ecx
00e9a30c push dword ptr [esp + 0x18]
00e9a310 lea esi [edi + 0xa30]
00e9a316 push dword ptr [esp + 0x20]
00e9a31a push dword ptr [esp + 0x28]
00e9a31e push ecx
00e9a31f mov ecx esi
00e9a321 call 0x10514ca
00e9a326 movups xmm0 xmmword ptr [esi]
00e9a329 add esp 0x14
00e9a32c movaps xmmword ptr [esp + 0x20] xmm0
00e9a331 mov ecx esi
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
