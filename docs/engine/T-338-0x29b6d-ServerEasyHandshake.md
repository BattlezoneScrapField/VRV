# ServerEasyHandshake (0x29b6d)

- Ticket: T-338
- RVA: `0x29b6d` / VA: `0xe09b6d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 38 bytes, decoded 38 bytes, 17 instructions
- Body SHA256: `e3f6e138f599140256b16a1a91d4c98cd6e72e2b4dc2cd43c00b75e9b265ba4a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x29b6d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x29b6d.txt`

<!-- procedure-contracts: 0x29b6d -->

## Observed static contract
- Direct callees observed: 0x29a9b (KeyAgreementResponder)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, push:3, lea:2, pop:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe09a9b

## Supported behavioral claims
This body a 17-instruction body over 38 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, push:3, lea:2, pop:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x29a9b (KeyAgreementResponder). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x29b6d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00e09b6d push ebp
00e09b6e mov ebp esp
00e09b70 mov edx dword ptr [ebp + 8]
00e09b73 push esi
00e09b74 mov esi ecx
00e09b76 mov eax dword ptr [edx]
00e09b78 mov dword ptr [esi] eax
00e09b7a lea ecx [esi + 8]
00e09b7d mov eax dword ptr [edx + 4]
00e09b80 mov dword ptr [esi + 4] eax
00e09b83 lea eax [edx + 8]
00e09b86 push eax
00e09b87 call 0xe09a9b
00e09b8c mov eax esi
00e09b8e pop esi
00e09b8f pop ebp
00e09b90 ret 4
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
