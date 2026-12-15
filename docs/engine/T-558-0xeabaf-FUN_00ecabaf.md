# FUN_00ecabaf (0xeabaf)

- Ticket: T-558
- RVA: `0xeabaf` / VA: `0xecabaf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 145 bytes, decoded 145 bytes, 54 instructions
- Body SHA256: `7d85bca245766d504d05c8a0cdc6a6161880385163e45137d8e8468b40392d8e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-558-0xeabaf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeabaf.txt`

<!-- procedure-contracts: 0xeabaf -->

## Observed static contract
- Direct callees observed: 0xe100b (FUN_00ec100b)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 6, "returns": 1}`
- Mnemonic profile: push:22, mov:15, call:7, lea:6, pop:3, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xec100b, 0x118f75c, 0x118f768, 0x118f774, 0x118f780, 0x118f788, 0x118f790

## Supported behavioral claims
A 54-instruction body over 145 retained bytes with 0 observed direct callers. Mnemonic profile: push:22, mov:15, call:7, lea:6, pop:3, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 6, "returns": 1}. Resolved callees (sample): 0xe100b (FUN_00ec100b). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeabaf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 54 instructions)
```asm
00ecabaf push ebp
00ecabb0 mov ebp esp
00ecabb2 push esi
00ecabb3 push edi
00ecabb4 mov edi dword ptr [ebp + 8]
00ecabb7 mov esi ecx
00ecabb9 push edi
00ecabba call 0xec100b
00ecabbf mov edx dword ptr [edi]
00ecabc1 lea eax [esi + 0x60]
00ecabc4 push 0x118f75c
00ecabc9 push 0x30
00ecabcb push eax
00ecabcc mov ecx edi
00ecabce call dword ptr [edx + 8]
00ecabd1 mov edx dword ptr [edi]
00ecabd3 lea eax [esi + 0x90]
00ecabd9 push 0x118f768
00ecabde push 0x30
00ecabe0 push eax
00ecabe1 mov ecx edi
00ecabe3 call dword ptr [edx + 8]
00ecabe6 mov edx dword ptr [edi]
00ecabe8 lea eax [esi + 0xc0]
00ecabee push 0x118f774
00ecabf3 push 0x30
00ecabf5 push eax
00ecabf6 mov ecx edi
00ecabf8 call dword ptr [edx + 8]
00ecabfb mov edx dword ptr [edi]
00ecabfd lea eax [esi + 0xf0]
00ecac03 push 0x118f780
```

## Acceptance
The per-RVA result in [acceptance-t558.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t558.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-558` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
