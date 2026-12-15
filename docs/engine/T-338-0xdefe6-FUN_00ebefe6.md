# FUN_00ebefe6 (0xdefe6)

- Ticket: T-338
- RVA: `0xdefe6` / VA: `0xebefe6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 66 bytes, decoded 66 bytes, 27 instructions
- Body SHA256: `a4b5398e9c0baaf1fe94477f2154e1d56b87c96336beaec52fdd62be508f7e51`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xdefe6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdefe6.txt`

<!-- procedure-contracts: 0xdefe6 -->

## Observed static contract
- Direct callees observed: 0xe6cb5 (FUN_00ec6cb5)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: push:10, mov:8, call:3, pop:3, lea:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x118e6c0, 0x118e6cc, 0xec6cb5

## Supported behavioral claims
This body a 27-instruction body over 66 retained bytes with 0 observed direct callers. Mnemonic profile: push:10, mov:8, call:3, pop:3, lea:2, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0xe6cb5 (FUN_00ec6cb5). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdefe6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00ebefe6 push ebp
00ebefe7 mov ebp esp
00ebefe9 push esi
00ebefea mov esi dword ptr [ebp + 8]
00ebefed push edi
00ebefee mov edi ecx
00ebeff0 mov ecx esi
00ebeff2 push 0x118e6c0
00ebeff7 mov edx dword ptr [esi]
00ebeff9 push 1
00ebeffb lea eax [edi + 0x164]
00ebf001 push eax
00ebf002 call dword ptr [edx + 0x4c]
00ebf005 mov edx dword ptr [esi]
00ebf007 lea eax [edi + 0x158]
00ebf00d push 0x118e6cc
00ebf012 push 0xc
00ebf014 push eax
00ebf015 mov ecx esi
00ebf017 call dword ptr [edx + 0x24]
00ebf01a push esi
00ebf01b mov ecx edi
00ebf01d call 0xec6cb5
00ebf022 pop edi
00ebf023 pop esi
00ebf024 pop ebp
00ebf025 ret 4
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
