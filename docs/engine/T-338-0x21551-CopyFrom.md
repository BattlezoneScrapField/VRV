# CopyFrom (0x21551)

- Ticket: T-338
- RVA: `0x21551` / VA: `0xe01551`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 16 instructions
- Body SHA256: `68f324dc0056c1ac6f196a57b9602bf655d09a8f82e8db1ee23e826b04f2e374`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x21551.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21551.txt`

<!-- procedure-contracts: 0x21551 -->

## Observed static contract
- Direct callees observed: 0x1eed32 (FUN_00fced32)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:4, pop:3, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfced32

## Supported behavioral claims
This body a 16-instruction body over 46 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, push:4, pop:3, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x1eed32 (FUN_00fced32). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21551; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00e01551 push ebp
00e01552 mov ebp esp
00e01554 push esi
00e01555 mov esi dword ptr [ebp + 8]
00e01558 push edi
00e01559 push esi
00e0155a mov edi ecx
00e0155c call 0xfced32
00e01561 mov eax dword ptr [esi + 0x16c]
00e01567 mov dword ptr [edi + 0x16c] eax
00e0156d mov eax dword ptr [esi + 0x170]
00e01573 mov dword ptr [edi + 0x170] eax
00e01579 pop edi
00e0157a pop esi
00e0157b pop ebp
00e0157c ret 4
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
