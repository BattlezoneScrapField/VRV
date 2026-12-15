# FUN_00f6ebbd (0x18ebbd)

- Ticket: T-338
- RVA: `0x18ebbd` / VA: `0xf6ebbd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 171 bytes, decoded 171 bytes, 48 instructions
- Body SHA256: `fd96b7d6ba6965772971b5c496cecb5cda094cbef3536aebc6fee2b74387ceb0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x18ebbd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18ebbd.txt`

<!-- procedure-contracts: 0x18ebbd -->

## Observed static contract
- Direct callees observed: 0x13fd80 (FUN_00f1fd80), 0x2118cd (FUN_00ff18cd), 0x224b71 (FUN_01004b71)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "calls_indirect": 3, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:16, push:9, call:6, je:5, test:4, pop:3, lea:2, cmp:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf1fd80, 0xff18cd, 0xf6ec23, 0xf6ec38, 0x1004b71, 0xf6ec38, 0xf6ec38, 0xf6ec4d

## Supported behavioral claims
This body a 48-instruction body over 171 retained bytes with 0 observed direct callers. Mnemonic profile: mov:16, push:9, call:6, je:5, test:4, pop:3, lea:2, cmp:1. Branch census: {"calls_direct": 3, "calls_indirect": 3, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x13fd80 (FUN_00f1fd80), 0x2118cd (FUN_00ff18cd), 0x224b71 (FUN_01004b71). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x18ebbd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 48 instructions)
```asm
00f6ebbd push ebp
00f6ebbe mov ebp esp
00f6ebc0 push esi
00f6ebc1 push edi
00f6ebc2 mov edi dword ptr [ebp + 8]
00f6ebc5 mov esi ecx
00f6ebc7 push edi
00f6ebc8 call 0xf1fd80
00f6ebcd lea eax [edi + 0x890]
00f6ebd3 push eax
00f6ebd4 lea ecx [esi + 0x890]
00f6ebda call 0xff18cd
00f6ebdf cmp byte ptr [esi + 0x864] 0
00f6ebe6 mov al byte ptr [edi + 0x850]
00f6ebec mov byte ptr [esi + 0x850] al
00f6ebf2 mov eax dword ptr [edi + 0x854]
00f6ebf8 mov dword ptr [esi + 0x854] eax
00f6ebfe mov al byte ptr [edi + 0x851]
00f6ec04 mov byte ptr [esi + 0x851] al
00f6ec0a je 0xf6ec23
00f6ec0c mov ecx dword ptr [esi + 0x880]
00f6ec12 test ecx ecx
00f6ec14 je 0xf6ec38
00f6ec16 push dword ptr [edi + 0x880]
00f6ec1c call 0x1004b71
00f6ec21 jmp 0xf6ec38
00f6ec23 mov ecx dword ptr [esi + 0x884]
00f6ec29 test ecx ecx
00f6ec2b je 0xf6ec38
00f6ec2d mov eax dword ptr [ecx]
00f6ec2f push dword ptr [edi + 0x884]
00f6ec35 call dword ptr [eax + 0x74]
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
