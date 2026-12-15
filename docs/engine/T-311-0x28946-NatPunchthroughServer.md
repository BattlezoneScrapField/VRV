# NatPunchthroughServer (0x28946)

- Ticket: T-311
- RVA: `0x28946` / VA: `0xe08946`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 122 bytes, decoded 122 bytes, 36 instructions
- Body SHA256: `d14d017a634b55f1be38938b87158edefd1000bcdcce494bd82ce500e4309e2f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-311-0x28946.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x28946.txt`

<!-- procedure-contracts: 0x28946 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x2b7a1 (OrderedList<RakNet::RakNetGUID,RakNet::NatPunchthroughServer::User*,&public:_static_int___cdecl_RakNet::NatPunchthroughServer::NatPunchthroughUserComp(struct_RakNet::RakNetGUID_const&,struct_RakNet::NatPunchthroughServer::User*_const&)>), 0x739be (__EH_epilog3)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: mov:22, push:3, call:3, lea:3, and:1, add:1, pop:1, rep movsd:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x1119df4, 0xe539f5, 0x11b5478, 0x11b53a0, 0xe0b7a1, 0xe539be

## Supported behavioral claims
This body a 36-instruction body over 122 retained bytes with 0 observed direct callers. Mnemonic profile: mov:22, push:3, call:3, lea:3, and:1, add:1, pop:1, rep movsd:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x2b7a1 (OrderedList<RakNet::RakNetGUID,RakNet::NatPunchthroughServer::User*,&public:_static_int___cdecl_RakNet::NatPunchthroughServer::NatPunchthroughUserComp(struct_RakNet::RakNetGUID_const&,struct_RakNet::NatPunchthroughServer::User*_const&)>), 0x739be (__EH_epilog3). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x28946; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00e08946 push 4
00e08948 mov eax 0x1119df4
00e0894d call 0xe539f5
00e08952 mov edi ecx
00e08954 mov dword ptr [ebp - 0x10] edi
00e08957 mov ebx dword ptr [ebp + 8]
00e0895a mov dword ptr [edi] 0x11b5478
00e08960 mov eax dword ptr [ebx + 4]
00e08963 mov dword ptr [edi + 4] eax
00e08966 mov eax dword ptr [ebx + 8]
00e08969 mov dword ptr [edi + 8] eax
00e0896c and dword ptr [ebp - 4] 0
00e08970 lea ecx [edi + 0x18]
00e08973 mov dword ptr [edi] 0x11b53a0
00e08979 mov eax dword ptr [ebx + 0x10]
00e0897c mov dword ptr [edi + 0x10] eax
00e0897f mov eax dword ptr [ebx + 0x14]
00e08982 mov dword ptr [edi + 0x14] eax
00e08985 lea eax [ebx + 0x18]
00e08988 push eax
00e08989 call 0xe0b7a1
00e0898e mov ax word ptr [ebx + 0x24]
00e08992 lea esi [ebx + 0x2c]
00e08995 mov word ptr [edi + 0x24] ax
00e08999 mov eax dword ptr [ebx + 0x28]
00e0899c mov dword ptr [edi + 0x28] eax
00e0899f add edi 0x2c
00e089a2 push 0x32
00e089a4 pop ecx
00e089a5 rep movsd dword ptr es:[edi] dword ptr [esi]
00e089a7 mov ecx dword ptr [ebp - 0x10]
00e089aa mov al byte ptr [ebx + 0xf4]
```

## Acceptance
The per-RVA result in [acceptance-t311.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t311.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-311` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
