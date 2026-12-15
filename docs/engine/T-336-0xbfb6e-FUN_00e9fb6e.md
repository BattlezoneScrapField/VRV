# FUN_00e9fb6e (0xbfb6e)

- Ticket: T-336
- RVA: `0xbfb6e` / VA: `0xe9fb6e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 22 instructions
- Body SHA256: `aa75b9ff3b24069d82d93ba55f4a868d810d5af1629d1b3114df58dc47736207`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xbfb6e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbfb6e.txt`

<!-- procedure-contracts: 0xbfb6e -->

## Observed static contract
- Direct callees observed: 0xc36f5 (FUN_00ea36f5)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:6, pop:3, call:2, cmp:1, je:1, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe9fb96, 0x1185e00, 0xea36f5

## Supported behavioral claims
This body a 22-instruction body over 54 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:6, pop:3, call:2, cmp:1, je:1, lea:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xc36f5 (FUN_00ea36f5). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbfb6e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00e9fb6e push ebp
00e9fb6f mov ebp esp
00e9fb71 push esi
00e9fb72 mov esi dword ptr [ebp + 8]
00e9fb75 push edi
00e9fb76 mov edi ecx
00e9fb78 cmp dword ptr [esi + 8] 0
00e9fb7c je 0xe9fb96
00e9fb7e mov edx dword ptr [esi]
00e9fb80 lea eax [edi + 0x170]
00e9fb86 push 0x1185e00
00e9fb8b push 4
00e9fb8d push eax
00e9fb8e mov ecx esi
00e9fb90 call dword ptr [edx + 0x94]
00e9fb96 push esi
00e9fb97 mov ecx edi
00e9fb99 call 0xea36f5
00e9fb9e pop edi
00e9fb9f pop esi
00e9fba0 pop ebp
00e9fba1 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
