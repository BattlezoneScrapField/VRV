# KeyAgreementResponder (0x29a9b)

- Ticket: T-338
- RVA: `0x29a9b` / VA: `0xe09a9b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 83 bytes, decoded 83 bytes, 35 instructions
- Body SHA256: `d70587294b1f7d9a52dcf6c27597bd305ae6e63a6572a29de9728330903f9893`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x29a9b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x29a9b.txt`

<!-- procedure-contracts: 0x29a9b -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x29b87 (ServerEasyHandshake)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:25, push:3, movsd:3, pop:3, ret:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 1
- Image immediates referenced: none

## Supported behavioral claims
This body a 35-instruction body over 83 retained bytes with 1 observed direct callers. Mnemonic profile: mov:25, push:3, movsd:3, pop:3, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x29b87 (ServerEasyHandshake). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x29a9b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00e09a9b push ebp
00e09a9c mov ebp esp
00e09a9e mov edx dword ptr [ebp + 8]
00e09aa1 push esi
00e09aa2 push edi
00e09aa3 mov esi edx
00e09aa5 mov edi ecx
00e09aa7 movsd dword ptr es:[edi] dword ptr [esi]
00e09aa8 movsd dword ptr es:[edi] dword ptr [esi]
00e09aa9 movsd dword ptr es:[edi] dword ptr [esi]
00e09aaa mov eax dword ptr [edx + 0xc]
00e09aad mov dword ptr [ecx + 0xc] eax
00e09ab0 mov eax dword ptr [edx + 0x10]
00e09ab3 mov dword ptr [ecx + 0x10] eax
00e09ab6 mov eax dword ptr [edx + 0x14]
00e09ab9 mov dword ptr [ecx + 0x14] eax
00e09abc mov eax dword ptr [edx + 0x18]
00e09abf mov dword ptr [ecx + 0x18] eax
00e09ac2 mov eax dword ptr [edx + 0x1c]
00e09ac5 mov dword ptr [ecx + 0x1c] eax
00e09ac8 mov eax dword ptr [edx + 0x20]
00e09acb mov dword ptr [ecx + 0x20] eax
00e09ace mov eax dword ptr [edx + 0x24]
00e09ad1 mov dword ptr [ecx + 0x24] eax
00e09ad4 mov eax dword ptr [edx + 0x28]
00e09ad7 mov dword ptr [ecx + 0x28] eax
00e09ada mov eax dword ptr [edx + 0x2c]
00e09add mov dword ptr [ecx + 0x2c] eax
00e09ae0 mov eax dword ptr [edx + 0x30]
00e09ae3 pop edi
00e09ae4 mov dword ptr [ecx + 0x30] eax
00e09ae7 mov eax ecx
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
