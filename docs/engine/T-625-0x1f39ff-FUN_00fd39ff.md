# FUN_00fd39ff (0x1f39ff)

- Ticket: T-625
- RVA: `0x1f39ff` / VA: `0xfd39ff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 87 bytes, decoded 87 bytes, 34 instructions
- Body SHA256: `1b171c434f15dfbae20950f0676188d51c30c7d153b84e51b63be246d8d14284`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-625-0x1f39ff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f39ff.txt`

<!-- procedure-contracts: 0x1f39ff -->

## Observed static contract
- Direct callees observed: 0x2043c8 (FUN_00fe43c8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 3, "returns": 1}`
- Mnemonic profile: push:13, mov:10, call:4, lea:3, pop:3, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11a40c0, 0x1187754, 0x11b7120, 0xfe43c8

## Supported behavioral claims
A 34-instruction body over 87 retained bytes with 0 observed direct callers. Mnemonic profile: push:13, mov:10, call:4, lea:3, pop:3, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 3, "returns": 1}. Resolved callees (sample): 0x2043c8 (FUN_00fe43c8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f39ff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 34 instructions)
```asm
00fd39ff push ebp
00fd3a00 mov ebp esp
00fd3a02 push esi
00fd3a03 mov esi dword ptr [ebp + 8]
00fd3a06 push edi
00fd3a07 mov edi ecx
00fd3a09 mov ecx esi
00fd3a0b push 0x11a40c0
00fd3a10 mov edx dword ptr [esi]
00fd3a12 push 1
00fd3a14 lea eax [edi + 0x4b0]
00fd3a1a push eax
00fd3a1b call dword ptr [edx + 0x4c]
00fd3a1e mov edx dword ptr [esi]
00fd3a20 lea eax [edi + 0x4b4]
00fd3a26 push 0x1187754
00fd3a2b push 4
00fd3a2d push eax
00fd3a2e mov ecx esi
00fd3a30 call dword ptr [edx + 0x30]
00fd3a33 mov edx dword ptr [esi]
00fd3a35 lea eax [edi + 0x4b8]
00fd3a3b push 0x11b7120
00fd3a40 push 4
00fd3a42 push eax
00fd3a43 mov ecx esi
00fd3a45 call dword ptr [edx + 0x30]
00fd3a48 push esi
00fd3a49 mov ecx edi
00fd3a4b call 0xfe43c8
00fd3a50 pop edi
00fd3a51 pop esi
```

## Acceptance
The per-RVA result in [acceptance-t625.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t625.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-625` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
