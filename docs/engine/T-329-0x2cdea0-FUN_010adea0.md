# FUN_010adea0 (0x2cdea0)

- Ticket: T-329
- RVA: `0x2cdea0` / VA: `0x10adea0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 331 bytes, decoded 331 bytes, 87 instructions
- Body SHA256: `4235093c23f78543225db661b7794def0d8a9cc0bdf5f8a6acb77f16946443ec`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x2cdea0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2cdea0.txt`

<!-- procedure-contracts: 0x2cdea0 -->

## Observed static contract
- Direct callees observed: 0x73e60 (FUN_00e53e60), 0x73e60 (FUN_00e53e60), 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x2ce015 (unnamed)
- Branch census: `{"calls_direct": 4, "calls_indirect": 5, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:22, push:16, call:9, test:4, je:4, lea:4, pop:4, sub:3, xor:2, movsd:2, sbb:2, mulsd:2
- SSE/FPU mnemonics: movsd, subsd
- Stack memory operands: 11
- Image immediates referenced: 0x123c034, 0x1133184, 0x10adf92, 0x10adf7a, 0x10adf22, 0x113320c, 0xe53e60, 0x10adf7a

## Supported behavioral claims
This body a 87-instruction body over 331 retained bytes with 1 observed direct callers. Mnemonic profile: mov:22, push:16, call:9, test:4, je:4, lea:4, pop:4, sub:3. Branch census: {"calls_direct": 4, "calls_indirect": 5, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0x73e60 (FUN_00e53e60), 0x73e60 (FUN_00e53e60), 0x32d6a8 (FUN_0110d6a8), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x2ce015 (unnamed). SSE/FPU mnemonics: movsd, subsd. These are static observations from the retained linear decode of 0x2cdea0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 87 instructions)
```asm
010adea0 push ebp
010adea1 mov ebp esp
010adea3 and esp 0xfffffff8
010adea6 sub esp 0x24
010adea9 mov eax dword ptr [0x123c034]
010adeae xor eax esp
010adeb0 mov dword ptr [esp + 0x20] eax
010adeb4 push ebx
010adeb5 push esi
010adeb6 push edi
010adeb7 mov edi ecx
010adeb9 nop dword ptr [eax]
010adec0 push -1
010adec2 push dword ptr [edi + 8]
010adec5 call dword ptr [0x1133184]
010adecb mov al byte ptr [edi + 0x20]
010adece test al al
010aded0 jne 0x10adf92
010aded6 cmp dword ptr [edi + 0x638] 0
010adedd je 0x10adf7a
010adee3 mov bl byte ptr [edi + 0x21]
010adee6 xorps xmm0 xmm0
010adee9 movsd qword ptr [esp + 0x10] xmm0
010adeef test bl bl
010adef1 je 0x10adf22
010adef3 mov esi dword ptr [0x12a8e18]
010adef9 lea eax [esp + 0x18]
010adefd push eax
010adefe call dword ptr [0x113320c]
010adf04 mov ecx dword ptr [esp + 0x18]
010adf08 sub ecx dword ptr [esi + 0x28]
010adf0b mov edx dword ptr [esp + 0x1c]
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
