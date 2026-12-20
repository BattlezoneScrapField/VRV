# FUN_00fdeba3 (0x1feba3)

- Ticket: T-643
- RVA: `0x1feba3` / VA: `0xfdeba3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 28 instructions
- Body SHA256: `c8b71ee27de4daea5553b8ffe5fb770242aec9fe129dcae5db6fe2d37a1622dc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-643-0x1feba3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1feba3.txt`

<!-- procedure-contracts: 0x1feba3 -->

## Observed static contract
- Direct callees observed: 0x1f6019 (FUN_00fd6019)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: push:10, mov:9, call:3, pop:3, lea:1, shl:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11b91cc, 0x11b91d4, 0xfd6019

## Supported behavioral claims
A 28-instruction body over 73 retained bytes with 0 observed direct callers. Mnemonic profile: push:10, mov:9, call:3, pop:3, lea:1, shl:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0x1f6019 (FUN_00fd6019). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1feba3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00fdeba3 push ebp
00fdeba4 mov ebp esp
00fdeba6 push esi
00fdeba7 mov esi dword ptr [ebp + 8]
00fdebaa push edi
00fdebab mov edi ecx
00fdebad mov ecx esi
00fdebaf push 0x11b91cc
00fdebb4 mov edx dword ptr [esi]
00fdebb6 push 1
00fdebb8 lea eax [edi + 0x4f8]
00fdebbe push eax
00fdebbf call dword ptr [edx + 0x4c]
00fdebc2 mov eax dword ptr [edi + 0x4d4]
00fdebc8 mov ecx esi
00fdebca mov edx dword ptr [esi]
00fdebcc push 0x11b91d4
00fdebd1 shl eax 2
00fdebd4 push eax
00fdebd5 push dword ptr [edi + 0x4d0]
00fdebdb call dword ptr [edx + 0x3c]
00fdebde push esi
00fdebdf mov ecx edi
00fdebe1 call 0xfd6019
00fdebe6 pop edi
00fdebe7 pop esi
00fdebe8 pop ebp
00fdebe9 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t643.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t643.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-643` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
